// SPDX-License-Identifier: GPL-2.0-only
/*
 * Weak defaults for the sched_assist entry points WALT calls.
 * See the comment inside for why these have to be weak.
 */
#include <linux/sched.h>
#include <linux/cgroup.h>
#include <linux/cpumask.h>
#include "walt.h"

/*
 * GT7 Pro 6.18 port: WALT is built into vmlinux (CONFIG_SCHED_WALT=y) while
 * sched_assist is a module (CONFIG_OPLUS_FEATURE_SCHED_ASSIST=m).  Built-in
 * code cannot reference module symbols, so every sched_assist entry point
 * WALT calls is declared weak here with a no-op default.  When the module
 * loads, its strong definitions take over; when it is absent, WALT simply
 * skips the UX-tuning layer instead of failing to link.
 */

/* Forward declarations so -Wmissing-prototypes is satisfied. */
bool set_ux_task_to_prefer_cpu(struct task_struct *p, int *target_cpu);
void oplus_check_preempt_wakeup(struct rq *rq, struct task_struct *p,
				bool *preempt, bool *nopreempt);
bool test_task_ux(struct task_struct *p);
bool should_ux_task_skip_cpu(struct task_struct *p, unsigned int dst_cpu);
bool should_ux_task_skip_eas(struct task_struct *p);
bool sa_skip_rt_sync(struct rq *rq, struct task_struct *p, bool *sync);
void adjust_rt_lowest_mask(struct task_struct *p, struct cpumask *local_cpu_mask,
			   int ret, bool force_adjust);
void oplus_update_tg_map(struct cgroup_subsys_state *css, bool initial);

#define WALT_SA_STUB __attribute__((weak))

WALT_SA_STUB bool set_ux_task_to_prefer_cpu(struct task_struct *p, int *target_cpu)
{
	return false;
}

WALT_SA_STUB void oplus_check_preempt_wakeup(struct rq *rq, struct task_struct *p,
					    bool *preempt, bool *nopreempt)
{
}

WALT_SA_STUB bool test_task_ux(struct task_struct *p)
{
	return false;
}

WALT_SA_STUB bool should_ux_task_skip_cpu(struct task_struct *p, unsigned int dst_cpu)
{
	return false;
}

WALT_SA_STUB bool should_ux_task_skip_eas(struct task_struct *p)
{
	return false;
}

WALT_SA_STUB bool sa_skip_rt_sync(struct rq *rq, struct task_struct *p, bool *sync)
{
	return false;
}

WALT_SA_STUB void adjust_rt_lowest_mask(struct task_struct *p,
				       struct cpumask *local_cpu_mask,
				       int ret, bool force_adjust)
{
}

WALT_SA_STUB void oplus_update_tg_map(struct cgroup_subsys_state *css, bool initial)
{
}

/*
 * GT7 Pro 6.18 port: the same built-in/module split applies to frame_boost.
 * WALT is in vmlinux, oplus_bsp_frame_boost is a module, so every frame_boost
 * entry point WALT calls needs a weak no-op default here.  When the module
 * loads its strong definitions replace these.
 */

bool is_fbg_task(struct task_struct *p);
bool frame_boost_enabled(void);
u64 fbg_ktime_get_ns(void);
bool fbg_freq_policy_util(unsigned int policy_flags, const struct cpumask *query_cpus,
			  unsigned long *util);
void fbg_add_update_freq_hook(void (*func)(struct rq *rq, unsigned int flags));
bool fbg_is_ed_task(struct task_struct *tsk, u64 wall_clock);
bool fbg_need_up_migration(struct task_struct *p, struct rq *rq);
bool fbg_rt_task_fits_capacity(struct task_struct *tsk, int cpu);
bool fbg_skip_migration(struct task_struct *tsk, int src_cpu, int dst_cpu);
int get_effect_stune_boost(struct task_struct *tsk, unsigned int type);
bool set_frame_group_task_to_perfer_cpu(struct task_struct *p, int *target_cpu);

unsigned int ed_task_boost_type;
unsigned int fbg_active;
unsigned int fbg_wall_clock;

WALT_SA_STUB bool is_fbg_task(struct task_struct *p)
{
	return false;
}

WALT_SA_STUB bool frame_boost_enabled(void)
{
	return false;
}

WALT_SA_STUB u64 fbg_ktime_get_ns(void)
{
	return 0;
}

WALT_SA_STUB bool fbg_freq_policy_util(unsigned int policy_flags,
				       const struct cpumask *query_cpus,
				       unsigned long *util)
{
	return false;
}

WALT_SA_STUB void fbg_add_update_freq_hook(void (*func)(struct rq *rq, unsigned int flags))
{
}

WALT_SA_STUB bool fbg_is_ed_task(struct task_struct *tsk, u64 wall_clock)
{
	return false;
}

WALT_SA_STUB bool fbg_need_up_migration(struct task_struct *p, struct rq *rq)
{
	return false;
}

WALT_SA_STUB bool fbg_rt_task_fits_capacity(struct task_struct *tsk, int cpu)
{
	return false;
}

WALT_SA_STUB bool fbg_skip_migration(struct task_struct *tsk, int src_cpu, int dst_cpu)
{
	return false;
}

WALT_SA_STUB int get_effect_stune_boost(struct task_struct *tsk, unsigned int type)
{
	return 0;
}

WALT_SA_STUB bool set_frame_group_task_to_perfer_cpu(struct task_struct *p, int *target_cpu)
{
	return false;
}

/* Remaining frame_boost entry points WALT references from vmlinux. */
void update_wake_up(struct task_struct *p);
void cpu_val_systrace_c(unsigned long val, unsigned int cpu, char *msg, int msg_id);
int sysctl_frame_boost_debug;

WALT_SA_STUB void update_wake_up(struct task_struct *p)
{
}

WALT_SA_STUB void cpu_val_systrace_c(unsigned long val, unsigned int cpu, char *msg, int msg_id)
{
}

/* oplus_overload (task_overload.c) entry points WALT calls from vmlinux. */
void walt_update_cluster_id(int min_cluster, int max_cluster);
bool test_task_overload(struct task_struct *task);

WALT_SA_STUB void walt_update_cluster_id(int min_cluster, int max_cluster)
{
}

WALT_SA_STUB bool test_task_overload(struct task_struct *task)
{
	return false;
}
