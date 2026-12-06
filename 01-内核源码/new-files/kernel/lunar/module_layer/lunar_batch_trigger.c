// SPDX-License-Identifier: GPL-2.0-only
/*
 * LunarKernel module layer: batch trigger.
 *
 * The last entry of /lib/modules/modules.load is this module.  Android's
 * first-stage init loads it while the initramfs is still the root, and its
 * init runs the in-kernel batch loader, which then loads everything listed in
 * /lib/modules/lunar_batch.load through the normal module load path.
 *
 * The batch loader reports the number of modules that failed; that must not
 * turn into a load failure here, because first-stage init treats a failing
 * entry of modules.load as fatal on user builds.  Failures are already logged
 * by the batch loader itself.
 *
 * Ported from Lunation-Studio/lunarkernel_vendor_oss core/module_layer
 * (GPL-2.0-only).
 */
#include <linux/module.h>
#include <linux/lunar_module_batch.h>

static int __init lunar_batch_trigger_init(void)
{
	lunar_module_batch_run();
	return 0;
}

static void __exit lunar_batch_trigger_exit(void)
{
}

module_init(lunar_batch_trigger_init);
module_exit(lunar_batch_trigger_exit);

MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("LunarKernel module batch trigger");
