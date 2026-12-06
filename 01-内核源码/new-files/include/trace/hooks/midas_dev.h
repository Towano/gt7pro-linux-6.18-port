/* SPDX-License-Identifier: GPL-2.0-only */
/* 6.18 port: MIDAS vendor hook declaration. */
#ifndef _TRACE_HOOKS_MIDAS_DEV_H
#define _TRACE_HOOKS_MIDAS_DEV_H

#include <linux/types.h>
#include <linux/tracepoint.h>
#include <trace/hooks/vendor_hooks.h>

struct task_struct;

DECLARE_HOOK(android_vh_midas_record_task_times,
	TP_PROTO(struct task_struct *p, u64 wall, u64 cpu),
	TP_ARGS(p, wall, cpu));

#endif /* _TRACE_HOOKS_MIDAS_DEV_H */
