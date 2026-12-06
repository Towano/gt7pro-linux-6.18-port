// SPDX-License-Identifier: GPL-2.0-only
/*
 * lunarlog: 把 panic 前的内核日志落盘到 ramoops console 区
 *
 * 背景
 *   6.18 内核在这台机器上 panic 在 core_initcall 之前：
 *   - pstore 的 pstore_init 是 late_initcall，接不住
 *   - earlycon 没有物理串口可输出
 *   - /dev/mem 与 /proc/kcore 都不存在
 *
 * 为什么不用 console
 *   register_console() 在没有匹配的 console= 参数时会直接放弃注册，
 *   自建 console 拿不到 printk。改用 kmsg_dump API 直接抽取内核日志缓冲区，
 *   这是 pstore 自己用的标准机制。
 *
 * 两段式
 *   1) early_param 阶段注册 a不依赖 mutex 的 panic notifier
 *      （atomic_notifier_chain_register 用 spinlock，sched_init 之前也安全）
 *   2) panic notifier 里：
 *      kmsg_dump_rewind + kmsg_dump_get_line 抽出全部日志
 *      -> 懒 ioremap 固定物理地址
 *      -> 按 persistent_ram_buffer 格式写进 ramoops console 区
 *
 * 为什么写 ramoops console 区
 *   设备上 ramoops 实际布局（ram.c 按 mem_size/console_size/pmsg_size 算出）：
 *     0x880000000  console 区  0x40000 (256 KiB)
 *     0x880040000  pmsg 区     0x200000 (2 MiB)
 *
 *   6.6 启动时它自己的 qcom_dynamic_ramoops 绑定这个区，
 *   persistent_ram_post_init() 发现 sig 匹配、size>0，就存成 old_log，
 *   /sys/fs/pstore/console-ramoops-0 直接可读；
 *   Android 的 init 本来就会把它复制到 /data/debugging/last_kmsg.txt。
 *
 * persistent_ram_buffer 格式（fs/pstore/ram_core.c:33）
 *   struct persistent_ram_buffer {
 *       uint32_t sig;      // 0
 *       atomic_t start;    // 4
 *       atomic_t size;     // 8
 *       uint8_t  data[];   // 12
 *   };
 *   ramoops_init_prz("console", ..., sig=0) -> persistent_ram_post_init 里 sig ^= 0x43474244
 *   所以 buffer->sig 必须是 0x43474244（不是 0x43474243 —— 那多异或了 PSTORE_TYPE_PMSG）。
 */
#include <linux/init.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/kmsg_dump.h>
#include <linux/notifier.h>
#include <linux/panic_notifier.h>
#include <linux/string.h>

#define LUNAR_ZONE_BASE		0x880000000ULL
#define LUNAR_ZONE_SIZE		0x40000U

#define LUNAR_PRZ_SIG		0x43474244U
#define LUNAR_PRZ_HDR		12U
#define LUNAR_DATA_MAX		(LUNAR_ZONE_SIZE - LUNAR_PRZ_HDR)

static char lunar_buf[LUNAR_DATA_MAX];
static u32 lunar_len;
static void __iomem *lunar_zone;
static int lunar_on;

/* 懒映射：panic 路径上直接用，不依赖 core_initcall 是否跑过 */
static void __iomem *lunar_get_zone(void)
{
	if (!lunar_zone)
		lunar_zone = ioremap(LUNAR_ZONE_BASE, LUNAR_ZONE_SIZE);
	return lunar_zone;
}

static void lunar_flush_to_zone(void)
{
	void __iomem *base = lunar_get_zone();
	u32 i;

	if (!base)
		return;

	writel(LUNAR_PRZ_SIG, base + 0);
	writel(0,            base + 4);	/* start */
	writel(lunar_len,    base + 8);	/* size */

	for (i = 0; i < lunar_len; i++)
		writeb(lunar_buf[i], base + LUNAR_PRZ_HDR + i);
}

/* 从内核日志缓冲区抽出全部行 */
static void lunar_capture(void)
{
	struct kmsg_dump_iter iter;
	char line[512];
	size_t len = 0;
	u32 out = 0;

	if (!lunar_on)
		return;

	kmsg_dump_rewind(&iter);

	while (kmsg_dump_get_line(&iter, false, line, sizeof(line), &len)) {
		if (!len)
			continue;
		if (out + len > LUNAR_DATA_MAX)
			break;
		memcpy(lunar_buf + out, line, len);
		out += len;
	}

	/* 缓冲区更小则从尾部保留最新内容 */
	if (out == 0) {
		kmsg_dump_rewind(&iter);
		if (kmsg_dump_get_buffer(&iter, false, lunar_buf,
					 LUNAR_DATA_MAX, &len))
			out = len;
	}

	lunar_len = out;
}

static int lunar_panic_cb(struct notifier_block *nb,
			  unsigned long event, void *data)
{
	lunar_capture();
	lunar_flush_to_zone();
	return NOTIFY_OK;
}

static struct notifier_block lunar_panic_nb = {
	.notifier_call = lunar_panic_cb,
	.priority = 0,
};

static int __init lunar_log_setup(char *str)
{
	if (!str || !*str)
		return 0;

	lunar_on = 1;
	atomic_notifier_chain_register(&panic_notifier_list, &lunar_panic_nb);

	return 0;
}
early_param("lunarlog", lunar_log_setup);

/* 正常启动路径上也落一次，便于确认这套机制本身工作 */
static int __init lunar_log_late(void)
{
	if (!lunar_on)
		return 0;
	lunar_capture();
	lunar_flush_to_zone();
	return 0;
}
late_initcall(lunar_log_late);
