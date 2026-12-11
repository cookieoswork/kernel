// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS 11 - Kernel Identity
 */

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/errno.h>

#define CKOS_NAME       "CookieOS"
#define CKOS_VERSION    "11.0"
#define CKOS_CODENAME   "Stardust"

static int ckos_id_show(struct seq_file *m, void *v)
{
    seq_puts(m, "CookieOS Kernel Identity\n");
    seq_puts(m, "------------------------\n");

    seq_printf(m, "Name:       %s\n", CKOS_NAME);
    seq_printf(m, "Version:    %s\n", CKOS_VERSION);
    seq_printf(m, "Codename:   %s\n", CKOS_CODENAME);

    return 0;
}

static int ckos_id_open(struct inode *inode, struct file *file)
{
    return single_open(file, ckos_id_show, NULL);
}

static const struct proc_ops ckos_id_ops = {
    .proc_open    = ckos_id_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

static int __init ckos_id_init(void)
{
    if (!proc_create("cookieos", 0444, NULL, &ckos_id_ops))
        return -ENOMEM;

    pr_info("CookieOS: Kernel identity initialized\n");

    return 0;
}

static void __exit ckos_id_exit(void)
{
    remove_proc_entry("cookieos", NULL);
}

module_init(ckos_id_init);
module_exit(ckos_id_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("CookieOS Developers");
MODULE_DESCRIPTION("CookieOS 11 kernel identity");