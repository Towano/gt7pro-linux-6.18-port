/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * 6.18 port stub: QCOM debug_symbol.h is not present on this tree.
 */
#ifndef _DRIVERS_SOC_QCOM_DEBUG_SYMBOL_H
#define _DRIVERS_SOC_QCOM_DEBUG_SYMBOL_H

#include <linux/types.h>

struct qcom_debug_symbols {
	unsigned long log_buf_addr;
	unsigned long log_first_idx_addr;
	unsigned long log_next_idx_addr;
	unsigned long rtb_phys_addr;
	unsigned long rtb_size_addr;
};

const char *qcom_debug_symbol_lookup(const char *name);
int qcom_debug_symbols_get(struct qcom_debug_symbols *syms);

#endif /* _DRIVERS_SOC_QCOM_DEBUG_SYMBOL_H */
