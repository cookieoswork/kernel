// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS Kernel Initialization
 *
 * Copyright (C) CookieOS Developers
 */

#include <linux/init.h>
#include <linux/kernel.h>

static int __init ckos_init(void)
{
    pr_info("CookieOS: Initializing kernel components\n");

    return 0;
}

early_initcall(ckos_init);