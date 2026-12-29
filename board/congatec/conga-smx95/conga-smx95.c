// SPDX-License-Identifier: GPL-2.0+
/*
 * congatec conga-SMX95, SMARC 2.1 module with NXP i.MX 95
 *
 * DDR and PMIC setup is not done here. On i.MX 95 the OEI firmware trains the
 * memory and the System Manager owns the PMIC, both before SPL starts.
 */

#include <errno.h>
#include <init.h>
#include <scmi_agent.h>
#include <asm/arch/sys_proto.h>
#include <dm/uclass.h>
#include <linux/bitops.h>
#include <linux/printk.h>
#include "../dts/upstream/src/arm64/freescale/imx95-power.h"

static int conga_power_domain(u32 domain, bool enable)
{
	struct udevice *dev;
	int ret;

	ret = uclass_get_device_by_name(UCLASS_CLK, "protocol@14", &dev);
	if (ret)
		return ret;

	return scmi_pwd_state_set(dev, 0, domain, enable ? 0 : BIT(30));
}

int board_init(void)
{
	int ret;

	/* The USB controllers and their PHYs live in the HSIO domain. */
	ret = conga_power_domain(IMX95_PD_HSIO_TOP, true);
	if (ret)
		pr_err("Cannot power up the HSIO domain: %d\n", ret);

	/* A module without USB must still reach the prompt. */
	return 0;
}

void board_quiesce_devices(void)
{
	int ret;

	ret = conga_power_domain(IMX95_PD_HSIO_TOP, false);
	if (ret)
		pr_err("Cannot power down the HSIO domain: %d\n", ret);
}
