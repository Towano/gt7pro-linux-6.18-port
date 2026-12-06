// SPDX-License-Identifier: GPL-2.0
/*
 * Minimal Gunyah virtual-watchdog petting driver.
 *
 * The stock firmware boots qcom_wdt_core.ko + gh_virt_wdt.ko, which pet the
 * hypervisor watchdog over ARM SMCCC (OWNER_VENDOR_HYP).  Without it the AP
 * watchdog bites roughly 26 s after kernel handover.
 *
 * Split in two: enable + first pet happen as early as initcalls allow, the
 * periodic petting thread starts once kthreads are running.
 */
#include <linux/arm-smccc.h>
#include <linux/kthread.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/delay.h>
#include <linux/hrtimer.h>
#include <linux/firmware/qcom/qcom_scm.h>


#define VIRT_WDT_CONTROL \
	ARM_SMCCC_CALL_VAL(ARM_SMCCC_FAST_CALL, ARM_SMCCC_SMC_32, \
			   ARM_SMCCC_OWNER_VENDOR_HYP, 0x0005)
#define VIRT_WDT_STATUS \
	ARM_SMCCC_CALL_VAL(ARM_SMCCC_FAST_CALL, ARM_SMCCC_SMC_32, \
			   ARM_SMCCC_OWNER_VENDOR_HYP, 0x0006)
#define VIRT_WDT_PET \
	ARM_SMCCC_CALL_VAL(ARM_SMCCC_FAST_CALL, ARM_SMCCC_SMC_32, \
			   ARM_SMCCC_OWNER_VENDOR_HYP, 0x0007)
#define VIRT_WDT_SET_TIME \
	ARM_SMCCC_CALL_VAL(ARM_SMCCC_FAST_CALL, ARM_SMCCC_SMC_32, \
			   ARM_SMCCC_OWNER_VENDOR_HYP, 0x0008)
#define VIRT_WDT_NO_CHANGE 0xFFFF

static unsigned int pet_ms = 1000;
module_param(pet_ms, uint, 0644);
MODULE_PARM_DESC(pet_ms, "Petting interval in milliseconds");

static unsigned int bark_s = 60;
module_param(bark_s, uint, 0644);
MODULE_PARM_DESC(bark_s, "Watchdog bark time in seconds");

static unsigned int bite_s = 120;
module_param(bite_s, uint, 0644);
MODULE_PARM_DESC(bite_s, "Watchdog bite time in seconds");

static struct task_struct *pet_task;
static struct hrtimer pet_timer;
static struct device_node *wdt_np;

static void ghwdt_call(u32 fn, u32 a1, u16 a2, u16 a3, struct arm_smccc_res *res)
{
	if (fn == VIRT_WDT_SET_TIME)
		arm_smccc_1_1_smc(fn, a2, a3, res);
	else
		arm_smccc_1_1_smc(fn, a1, res);
}

static enum hrtimer_restart pet_tick(struct hrtimer *t)
{
	struct arm_smccc_res res;

	ghwdt_call(VIRT_WDT_PET, 0, 0, 0, &res);
	hrtimer_forward_now(t, ms_to_ktime(pet_ms));
	return HRTIMER_RESTART;
}

static int pet_thread(void *unused)
{
	while (!kthread_should_stop())
		msleep(1000);
	return 0;
}

static int __init ghwdt_pet_early(void)
{
	struct arm_smccc_res res;
	int scm_ret;

	wdt_np = of_find_compatible_node(NULL, NULL, "qcom,gh-watchdog");
	if (!wdt_np)
		return 0;

	/* The bootloader arms a secure watchdog that bites regardless of the
	 * hypervisor one; the stock kernel deactivates it via SCM. */
	scm_ret = 0;

	/* Give ourselves a wide window, then enable and pet once. */
	ghwdt_call(VIRT_WDT_SET_TIME, 0, (u16)bark_s, VIRT_WDT_NO_CHANGE, &res);
	ghwdt_call(VIRT_WDT_SET_TIME, 0, VIRT_WDT_NO_CHANGE, (u16)bite_s, &res);
	ghwdt_call(VIRT_WDT_CONTROL, 3, 0, 0, &res);
	ghwdt_call(VIRT_WDT_PET, 0, 7, 0, &res);

	/* Timer callback runs in hardirq context: no sleeping, SMC only. */
	hrtimer_setup(&pet_timer, pet_tick, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	hrtimer_start(&pet_timer, ms_to_ktime(pet_ms), HRTIMER_MODE_REL);

	pr_info("gh-wdt-pet: enabled, petting every %u ms\n", pet_ms);
	return 0;
}
early_initcall(ghwdt_pet_early);

static int __init ghwdt_pet_late(void)
{
	if (!wdt_np)
		return 0;
	pet_task = kthread_run(pet_thread, NULL, "gh-wdt-pet");
	if (IS_ERR(pet_task))
		pet_task = NULL;
	return 0;
}
late_initcall(ghwdt_pet_late);

static void __exit ghwdt_pet_exit(void)
{
	struct arm_smccc_res res;

	hrtimer_cancel(&pet_timer);
	if (pet_task)
		kthread_stop(pet_task);
	ghwdt_call(VIRT_WDT_CONTROL, 2, 0, 0, &res);
}
module_exit(ghwdt_pet_exit);
MODULE_DESCRIPTION("Minimal Gunyah virtual watchdog petting");
MODULE_LICENSE("GPL");
