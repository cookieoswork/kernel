// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS 11 Sysfs Interface
 *
 * Copyright (C) CookieOS Developers
 */

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/errno.h>

#define CKOS_VERSION "11.0"

static struct kobject *ckos_kobj;

static ssize_t version_show(struct kobject *kobj,
                            struct kobj_attribute *attr,
                            char *buf)
{
    return sysfs_emit(buf, "%s\n", CKOS_VERSION);
}

static struct kobj_attribute version_attr =
    __ATTR_RO(version);

static int __init ckos_sysfs_init(void)
{
    int ret;

    ckos_kobj = kobject_create_and_add("cookieos", kernel_kobj);

    if (!ckos_kobj) {
        pr_err("CookieOS: Failed to create sysfs directory\n");
        return -ENOMEM;
    }

    ret = sysfs_create_file(ckos_kobj, &version_attr.attr);

    if (ret) {
        pr_err("CookieOS: Failed to create sysfs version entry\n");
        kobject_put(ckos_kobj);
        ckos_kobj = NULL;
        return ret;
    }

    pr_info("CookieOS: Initialized /sys/kernel/cookieos\n");

    return 0;
}

late_initcall(ckos_sysfs_init);
