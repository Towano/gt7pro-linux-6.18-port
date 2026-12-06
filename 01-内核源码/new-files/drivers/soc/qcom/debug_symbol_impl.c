// SPDX-License-Identifier: GPL-2.0-only
/*
 * 6.18 port: 盘上没有 QCOM debug_symbol.c，oplus dfr 的 dump_device_info 需要
 * qcom_debug_symbol_lookup。这里给一个基于 kallsyms 的最小实现。
 */
#include "debug_symbol.h"
#include <linux/kallsyms.h>
#include <linux/module.h>
#include <linux/string.h>

const char *qcom_debug_symbol_lookup(const char *name)
{
	unsigned long addr;

	if (!name)
		return NULL;
	addr = kallsyms_lookup_name(name);
	if (!addr)
		return NULL;
	return name;
}
EXPORT_SYMBOL_GPL(qcom_debug_symbol_lookup);
