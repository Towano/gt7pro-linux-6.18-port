// SPDX-License-Identifier: GPL-2.0-only
/*
 * Minimal stand-ins for the OPlus sched-assist symbols that WALT references.
 *
 * The real definitions live in vendor/oplus/kernel/cpu/sched/sched_assist/
 * sa_common.c, which we are not porting. Everything here is either debug
 * output (systrace markers) or pause-client bookkeeping used only for that
 * same output, so empty values keep WALT correct; only the systrace lines
 * are missing.
 */

#include <linux/cpumask.h>
#include <linux/percpu.h>
#include <linux/kernel.h>
#include <linux/sched.h>

#include "walt.h"

/* Same shape as OPlus: one int per pause client type per CPU. */
#ifndef OPLUS_MAX_PAUSE_TYPE
#define OPLUS_MAX_PAUSE_TYPE 8
#endif

cpumask_t cur_cpus_halt_mask = { CPU_BITS_NONE };
EXPORT_SYMBOL(cur_cpus_halt_mask);

cpumask_t cur_cpus_phalt_mask = { CPU_BITS_NONE };
EXPORT_SYMBOL(cur_cpus_phalt_mask);

DEFINE_PER_CPU(int[OPLUS_MAX_PAUSE_TYPE], oplus_cur_pause_client);
EXPORT_SYMBOL(oplus_cur_pause_client);

/*
 * OPlus prints the halt masks and per-CPU pause-client state to systrace.
 * We keep the function so walt_halt.c links, but there is no state to print
 * until the halt-mask feature itself is ported.
 */
void sa_corectl_systrace_c(void)
{
}
EXPORT_SYMBOL(sa_corectl_systrace_c);
