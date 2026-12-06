/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
/*
 * 6.18 port stub: QCOM private qg.h is not present on this tree.
 * Only the symbols referenced by oplus charger modules are declared here.
 */
#ifndef _UAPI_LINUX_QG_H
#define _UAPI_LINUX_QG_H

#include <linux/types.h>

#define QG_SOC_FULL		100
#define QG_SOC_EMPTY		0

struct qg_param {
	__s32	 batt_soc;
	__s32	 batt_temp;
	__s32	 batt_volt;
	__s32	 batt_curr;
	__s32	 batt_fcc;
	__s32	 batt_cc;
};

#endif /* _UAPI_LINUX_QG_H */
