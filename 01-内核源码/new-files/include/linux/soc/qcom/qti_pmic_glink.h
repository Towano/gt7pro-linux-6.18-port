/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * 6.18 port stub: the QTI PMIC glink interface is not present on this tree.
 * Declared here so that oplus charger modules build; symbols are resolved at
 * module load time from the QCOM glink provider when it exists.
 */
#ifndef _LINUX_SOC_QCOM_QTI_PMIC_GLINK_H
#define _LINUX_SOC_QCOM_QTI_PMIC_GLINK_H

#include <linux/types.h>
#include <linux/platform_device.h>

#define PMIC_GLINK_MAX_PAYLOAD_BYTES	128

/* 6.18 port: struct pmic_glink_hdr 由 <linux/soc/qcom/pmic_glink.h> 提供 */
#include <linux/soc/qcom/pmic_glink.h>

enum pmic_glink_state {
	PMIC_GLINK_STATE_DOWN = 0,
	PMIC_GLINK_STATE_UP,
};

struct pmic_glink_client;

struct pmic_glink_client_data {
	u32 id;
	const char *name;
	void *priv;
	void (*state_cb)(void *priv, enum pmic_glink_state state);
	int (*msg_cb)(void *priv, void *data, size_t len);
};

struct pmic_glink_client *pmic_glink_register_client(struct device *dev,
						     const struct pmic_glink_client_data *data);
void pmic_glink_unregister_client(struct pmic_glink_client *client);
int pmic_glink_write(struct pmic_glink_client *client, void *data, size_t len);

#endif /* _LINUX_SOC_QCOM_QTI_PMIC_GLINK_H */
