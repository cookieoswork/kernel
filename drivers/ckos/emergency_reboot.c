// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS 11 Emergency Reboot
 *
 * Ctrl + Shift + F6 triggers an immediate emergency reboot.
 */

#include <linux/init.h>
#include <linux/keyboard.h>
#include <linux/notifier.h>
#include <linux/reboot.h>
#include <linux/printk.h>
#include <linux/input.h>

static int ckos_emergency_reboot(struct notifier_block *nb,
                                 unsigned long action,
                                 void *data)
{
    struct keyboard_notifier_param *param = data;

    if (action != KBD_KEYSYM)
        return NOTIFY_DONE;

    if (!param->down)
        return NOTIFY_DONE;

    if (param->value != KEY_F6)
        return NOTIFY_DONE;

    if (!(param->shift & (1 << KG_CTRL)))
        return NOTIFY_DONE;

    if (!(param->shift & (1 << KG_SHIFT)))
        return NOTIFY_DONE;

    pr_emerg("CookieOS: Emergency reboot requested (Ctrl+Shift+F6)\n");

    emergency_restart();

    return NOTIFY_STOP;
}

static struct notifier_block ckos_emergency_reboot_nb = {
    .notifier_call = ckos_emergency_reboot,
};

static int __init ckos_emergency_reboot_init(void)
{
    int ret;

    ret = register_keyboard_notifier(&ckos_emergency_reboot_nb);

    if (ret) {
        pr_err("CookieOS: Failed to register emergency reboot shortcut\n");
        return ret;
    }

    pr_info("CookieOS: Ctrl+Shift+F6 emergency reboot enabled\n");

    return 0;
}

early_initcall(ckos_emergency_reboot_init);
