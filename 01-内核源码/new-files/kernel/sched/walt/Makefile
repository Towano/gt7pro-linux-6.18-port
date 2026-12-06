# WALT (Window Assisted Load Tracking) for GT7 Pro on 6.18
obj-$(CONFIG_SCHED_WALT) += walt_main.o

walt_main-y := walt.o boost.o walt_halt.o trace.o input-boost.o \
               walt_oplus_stubs.o \
               walt_lb.o walt_rt.o walt_cfs.o walt_tp.o walt_config.o \
               walt_debug.o pipeline.o smart_freq.o walt_storage_lb.o \
               mvp_locking.o sched_avg.o fixup.o walt_cycles.o \
               walt_cpufreq_cycle_cntr_driver.o walt_gclk_cycle_counter_driver.o \
               core_ctl.o cpufreq_walt.o sysctl.o penalty.o preemptirq_long.o \
               walt_oplus_compat.o debugfs.o
