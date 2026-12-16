// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS Security
 *
 * CookieOS 11 kernel security interface.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

#define CKOS_SECURITY_VERSION "1.0"

static int ckos_security_show(struct seq_file *m, void *v)
{
    seq_printf(m, "CookieOS Security\n");
    seq_printf(m, "Version: %s\n", CKOS_SECURITY_VERSION);
    seq_printf(m, "Kernel: Linux\n");
    seq_printf(m, "Status: Active\n");

    return 0;
}

static int ckos_security_open(struct inode *inode, struct file *file)
{
    return single_open(file, ckos_security_show, NULL);
}

static const struct proc_ops ckos_security_ops = {
    .proc_open = ckos_security_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static int __init ckos_security_init(void)
{
    proc_create("cookieos_security", 0444, NULL,
                &ckos_security_ops);

    pr_info("CookieOS: Security initialized\n");

    return 0;
}

static void __exit ckos_security_exit(void)
{
    remove_proc_entry("cookieos_security", NULL);

    pr_info("CookieOS: Security unloaded\n");
}

module_init(ckos_security_init);
module_exit(ckos_security_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("CookieOS Developers");
MODULE_DESCRIPTION("CookieOS 11 Kernel Security");
MODULE_VERSION(CKOS_SECURITY_VERSION);