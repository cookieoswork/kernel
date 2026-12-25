// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS Retail Configuration
 *
 * Copyright (C) CookieOS Developers
 */

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/errno.h>

#include "procfs.h"

static bool ckos_retail_enabled;
static char ckos_retail_company[128];

static int __init ckos_retail_setup(char *str)
{
    if (!str)
        return 0;

    if (kstrtobool(str, &ckos_retail_enabled))
        return 0;

    pr_info("CookieOS: Retail mode %s\n",
            ckos_retail_enabled ? "enabled" : "disabled");

    return 1;
}
__setup("cookieos.retail=", ckos_retail_setup);

static int __init ckos_retail_company_setup(char *str)
{
    if (!str)
        return 0;

    if (strscpy(ckos_retail_company, str,
                sizeof(ckos_retail_company)) < 0)
        return 0;

    pr_info("CookieOS: Retail company: %s\n",
            ckos_retail_company);

    return 1;
}
__setup("cookieos.retail.company=", ckos_retail_company_setup);

static int ckos_retailconf_show(struct seq_file *m, void *v)
{
    seq_printf(m, "Retail: %s\n",
               ckos_retail_enabled ? "enabled" : "disabled");

    seq_printf(m, "Company: %s\n",
               ckos_retail_company);

    return 0;
}

static int __init ckos_retailconf_init(void)
{
    if (!ckos_proc_root)
        return -ENOENT;

    if (!proc_create_single("retailconf", 0444,
                            ckos_proc_root,
                            ckos_retailconf_show))
        return -ENOMEM;

    pr_info("CookieOS: Created /proc/ckos/retailconf\n");

    return 0;
}

late_initcall(ckos_retailconf_init);
