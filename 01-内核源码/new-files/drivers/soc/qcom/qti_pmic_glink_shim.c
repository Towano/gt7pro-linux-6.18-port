// SPDX-License-Identifier: GPL-2.0-only
/*
 * 6.18 port: QTI 风格 pmic_glink 适配层。
 *
 * 欧加 charger/wireless_pen 用的是 QTI 接口：
 *   pmic_glink_register_client(dev, const struct pmic_glink_client_data *)
 *   pmic_glink_unregister_client(client)
 *   pmic_glink_write(client, data, len)
 * 6.18 上游提供的是：
 *   devm_pmic_glink_client_alloc(dev, id, cb, pdr, priv)
 *   pmic_glink_client_register(client)
 *   pmic_glink_send(client, data, len)
 * 这里把前者实现在后者之上，欧加源码保持原样。
 */
#include <linux/device.h>
#include <linux/err.h>
#include <linux/export.h>
#include <linux/slab.h>
#include <linux/soc/qcom/pmic_glink.h>
#include <linux/soc/qcom/qti_pmic_glink.h>

struct qti_glink_wrap {
	struct pmic_glink_client *client;
	const struct pmic_glink_client_data *data;
	bool registered;
};

static void qti_glink_msg_cb(const void *data, size_t len, void *priv)
{
	struct qti_glink_wrap *w = priv;

	if (w && w->data && w->data->msg_cb)
		w->data->msg_cb(w->data->priv, (void *)data, len);
}

static void qti_glink_pdr_cb(void *priv, int state)
{
	struct qti_glink_wrap *w = priv;

	if (w && w->data && w->data->state_cb)
		w->data->state_cb(w->data->priv,
				  state ? PMIC_GLINK_STATE_UP : PMIC_GLINK_STATE_DOWN);
}

struct pmic_glink_client *pmic_glink_register_client(struct device *dev,
		const struct pmic_glink_client_data *data)
{
	struct qti_glink_wrap *w;

	if (!dev || !data)
		return ERR_PTR(-EINVAL);

	w = kzalloc(sizeof(*w), GFP_KERNEL);
	if (!w)
		return ERR_PTR(-ENOMEM);

	w->data = data;
	w->client = devm_pmic_glink_client_alloc(dev, data->id,
						 qti_glink_msg_cb,
						 qti_glink_pdr_cb, w);
	if (IS_ERR(w->client)) {
		struct pmic_glink_client *err = w->client;

		kfree(w);
		return err;
	}

	pmic_glink_client_register(w->client);
	w->registered = true;

	return (struct pmic_glink_client *)w;
}
EXPORT_SYMBOL_GPL(pmic_glink_register_client);

void pmic_glink_unregister_client(struct pmic_glink_client *client)
{
	struct qti_glink_wrap *w = (struct qti_glink_wrap *)client;

	if (!w)
		return;
	/* 6.18 用 devm 管理生命周期，这里只释放自己的包装 */
	kfree(w);
}
EXPORT_SYMBOL_GPL(pmic_glink_unregister_client);

int pmic_glink_write(struct pmic_glink_client *client, void *data, size_t len)
{
	struct qti_glink_wrap *w = (struct qti_glink_wrap *)client;

	if (!w || !w->client)
		return -EINVAL;
	return pmic_glink_send(w->client, data, len);
}
EXPORT_SYMBOL_GPL(pmic_glink_write);
