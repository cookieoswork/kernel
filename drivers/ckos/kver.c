// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS Kernel Version
 *
 * Copyright (C) CookieOS Developers
*/

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/utsname.h>

#include "procfs.h"

static int ckos_kver_show(struct seq_file *m, void *v)
{
    seq_printf(m, "CookieOS %s\n", init_uts_ns.name.release);
    return 0;
}

static int ckos_kver_open(struct inode *inode, struct file *file)
{
    return single_open(file, ckos_kver_show, NULL);
}

static const struct proc_ops ckos_kver_ops = {
    .proc_open = ckos_kver_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static int __init ckos_kver_init(void)
{
    proc_create("kver", 0444, ckos_proc_root, &ckos_kver_ops);

    pr_info("CookieOS: Kernel version interface initialized\n");

    return 0;
}

late_initcall(ckos_kver_init);