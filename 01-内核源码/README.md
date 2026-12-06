# GT7 Pro (RMX5010) — Linux 6.18 移植：内核源码

6.18.39 主线树 → RMX5010（真我 GT7 Pro，Qualcomm sm8750 "sun"）的移植改动。

基线：AOSP `android17-6.18`，**v6.18.39**，HEAD `e08973117`
（`https://android.googlesource.com/kernel/common`）

---

## 目录

```
patches/        16 个补丁，按编号顺序打
new-files/      125 个新增源码，路径相对内核树根
config/         gt7pro_defconfig（本机实际使用的 .config）
new-files.txt   新增文件清单（125 行）
patches.sha256  补丁校验和（16 行）
apply.sh        一键脚本
```

## 用法

```bash
# 1. 取干净基线
git clone https://android.googlesource.com/kernel/common -b android17-6.18 linux-6.18
cd linux-6.18
git checkout e08973117

# 2. 铺文件 + 打补丁
/path/to/apply.sh "$PWD"

# 3. 配置与编译
cp /path/to/config/gt7pro_defconfig arch/arm64/configs/
make ARCH=arm64 LLVM=1 O=out gt7pro_defconfig
make -j"$(nproc)" ARCH=arm64 LLVM=1 O=out Image
```

`apply.sh` 会先校验 `patches.sha256`，再逐条应用补丁，任何一条失败就以非零退出。

---

## 补丁清单

| 补丁 | 文件数 | 内容 |
|---|---:|---|
| `01-构建与Kconfig` | 6 | `Kconfig.ext`、`drivers/Kconfig`、`drivers/Makefile`（**`phy/` 移到 `reset/` 之后、`ufs/` 移到 `interconnect/` 之后**）、`init/Kconfig`、`init/Makefile`、`usr/Kconfig` |
| `02-时钟驱动` | 13 | clk 框架扩展（`clk-branch`、`clk-regmap`、`clk-rcg`、`common`、`gdsc`）、`clk-rpmh`（**新增 `RPMH_CXO_PAD_CLK` 27–30 号**）、`qcom,rpmh.h` |
| `03-稳压器` | 2 | `drivers/regulator` 的 Kconfig/Makefile 入口 |
| `04-互连ICC` | 3 | `interconnect/core.c`、`qcom/icc-rpmh.c`（initcall 改 `device_initcall`）、`qcom/sm8750.c`（**66 个 slave 常量改 512 起 + 120 处数组下标对齐**） |
| `05-UFS` | 7 | `ufshcd.c`、`ufs-qcom.c/.h`、`ufshcd-pltfrm.c/.h`、host 的 Kconfig/Makefile |
| `06-PHY` | 1 | `phy-qcom-qmp-ufs.c` |
| `07-USB` | 4 | `drivers/usb` 与 `drivers/usb/phy` 的 Kconfig/Makefile 入口 |
| `08-PINCTRL` | 3 | `pinctrl-msm.c`、`pinctrl-sm8750.c`、Kconfig |
| `09-RPMH与SMEM` | 6 | `rpmh-rsc.c`、`rpmh.c`、`rpmh-internal.h`、`llcc-qcom.c`、Kconfig/Makefile |
| `10-SCM与PSCI` | 5 | `qcom_scm.c/.h`、`psci.c`、firmware/qcom Kconfig |
| `11-IOMMU` | 2 | `arm-smmu.c`、`arm-smmu-qcom.c` |
| `12-设备模型` | 5 | `base/core.c`、`base/dd.c`、`base/pinctrl.c`、`base/platform.c`、`of/platform.c` |
| `13-WALT` | 3 | `include/linux/sched.h`、`kernel/sched/Makefile`、`kernel/sched/sched.h` |
| `14-其他内核` | 9 | `arch/arm64/kernel/setup.c`、`auditsc.c`、`module/main.c`、`panic.c`、`printk.c`、`memcontrol.c`、`initramfs.c`、`main.c` |
| `15-看门狗` | 2 | `drivers/watchdog` 的 Kconfig/Makefile 入口 |
| `16-内核Makefile` | 1 | `kernel/Makefile` 加 `obj-y += lunar/` |

---

## 新增文件（125）

| 目录 | 文件数 | 内容 |
|---|---:|---|
| `kernel/sched/walt/` | 35 | WALT 调度器 |
| `drivers/clk/qcom/` | 22 | sun 平台各时钟控制器（`gcc-sun`、`camcc-sun`、`dispcc-sun`、`videocc-sun`、`gpucc-sun`、`evacc-sun`、`tcsrcc-sun`、`cambistmclkcc-sun`、`debugcc-sun`）、`gdsc-regulator.c`、`vdd-class` |
| `include/linux/` | 14 | `clk/qcom.h`、`sched/walt.h`、`usb/repeater.h`、`usb/dwc3-msm.h`、`regulator/*`、`memory_monitor.h` 等 |
| `drivers/ufs/host/` | 11 | `ufsfeature`、`ufshid`、`ufsringbuf`、`ufstw`、`ufshcd-crypto-qti` |
| `include/dt-bindings/` | 10 | 各 sun 时钟控制器 DT 绑定 + `rpmh-regulator-levels.h` |
| `drivers/usb/` | 7 | `phy-msm-m31-eusb2.c`、`phy-msm-snps-eusb2.c`、`phy-msm-ssusb-qmp.c`、`repeater/` |
| `drivers/soc/qcom/` | 6 | `crm.c`、`crm-v2.c`、`qcom_dynamic_ramoops.c`、`qti_pmic_glink_shim.c`、`debug_symbol*` |
| `kernel/lunar/` | 5 | `Kconfig`、`Makefile`、`module_layer/` |
| `drivers/regulator/` | 2 | `rpmh-regulator.c`、`proxy-consumer.c` |
| `vendor/` + `drivers/vendor/` | 4 | 可选的 OPLUS vendor 钩子（见下） |
| `include/soc/` | 4 | `qcom/crm.h`、`qcom/minidump.h`、`qcom/of_common.h`、`oplus/dft/olc.h` |
| 其他 | 5 | `drivers/watchdog/ghwdt_pet.c`、`init/lunar_log.c`、`include/ufs/ufshcd-crypto-qti.h`、`include/uapi/linux/qg.h`、`include/trace/hooks/midas_dev.h` |

### 关于 vendor/

`vendor/Kconfig`、`vendor/Makefile`、`drivers/vendor/Kconfig`、`drivers/vendor/Makefile` 这
4 个文件是**空钩子**。OPLUS 厂商模块树（`vendor/oplus`，约 100 MB）是独立的源码
发布，不在本移植里。空钩子让 `01` 补丁里的 `source "vendor/Kconfig"` 和
`obj-y += vendor/` 在没有厂商树时也能配置、编译通过。有厂商树时，把这 4 个文件
替换成厂商原版即可。

---

## 当前状态（2026-12-07 00:49 实测）

**已验证**：本包在干净的 `e08973117` 快照上，铺 125 个新增文件 + 打 16 个补丁 +
用 `config/gt7pro_defconfig` 配置 + `make Image`，全部通过，产出 `Image` 49,797,632 B，
零编译错误。

**已打通**：6.18 能起来跑到 UFS 阶段；时钟、稳压器、PHY、pinctrl、RPMH、SCM、IOMMU
全部 probe 成功。

**未打通**：`ufs_qcom_icc_init()` 仍返回 `-EPROBE_DEFER`。

根因已定位并修复：`drivers/interconnect/qcom/sm8750.c` 里 14 张节点表用「各 provider
从 0 开始的小号」当数组下标，而设备树 `interconnects` 用的是厂商全局号（UFS 是
52 / 513 / 2 / 544），查 52 落在只有 7 个槽的 `aggre1_noc_nodes` 上越界返回
`-EINVAL`，又被 `of_icc_get_from_provider()` 统一包成 `-EPROBE_DEFER` 抛出，所以
早期探针全指向「时序」而不是越界。120 处下标已改成全局号，离线建图两条路径都
连通：

```
ufs-ddr:  52 -> 548 -> 8 -> 552 -> 28 -> 553 -> 3 -> 513
cpu-ufs:  2 -> 551 -> 14 -> 562 -> 35 -> 544
```

**未上机确认**：ICC 修好后 UFS 能不能真的起来。上一轮带编码睡眠的实测
DELTA 38.97 s（无探针基线 28.46 s），+10.5 s 小于最短的失败编码 25 s，说明四个
失败分支都没触发，但成功分支的 15 s 编码还没跑。
