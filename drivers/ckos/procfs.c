// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS Procfs
 *
 * Copyright (C) CookieOS Developers
 */

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>

#include "procfs.h"

struct proc_dir_entry *ckos_proc_root;

int ckos_proc_init(void)
{
    ckos_proc_root = proc_mkdir("ckos", NULL);

    if (!ckos_proc_root)
        return -ENOMEM;

    pr_info("CookieOS: Initialized /proc/ckos\n");

    return 0;
}

core_initcall(ckos_proc_init);