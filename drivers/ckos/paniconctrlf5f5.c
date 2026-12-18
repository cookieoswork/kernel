// SPDX-License-Identifier: GPL-2.0
/*
 * CookieOS Panic Controller
 *
 * Trigger: Ctrl + F5 + F5
 *
 * Copyright (C) CookieOS Developers
 */

#include <linux/input.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>

static bool ctrl_pressed;
static bool first_f5;

static void ckos_panic_event(struct input_handle *handle,
                             unsigned int type,
                             unsigned int code,
                             int value)
{
    if (type != EV_KEY)
        return;

    if (code == KEY_LEFTCTRL || code == KEY_RIGHTCTRL) {
        ctrl_pressed = value != 0;
        if (!ctrl_pressed)
            first_f5 = false;
        return;
    }

    if (code != KEY_F5)
        return;

    if (value == 0)
        return;

    if (!ctrl_pressed)
        return;

    if (value == 2)
        return;

    if (first_f5) {
        panic("CookieOS: Manual panic triggered by Ctrl+F5+F5");
    }

    first_f5 = true;
}

static int ckos_panic_connect(struct input_handler *handler,
                              struct input_dev *dev,
                              const struct input_device_id *id)
{
    struct input_handle *handle;
    int error;

    handle = kzalloc(sizeof(*handle), GFP_KERNEL);
    if (!handle)
        return -ENOMEM;

    handle->dev = dev;
    handle->handler = handler;
    handle->name = "ckos-panic-controller";

    error = input_register_handle(handle);
    if (error) {
        kfree(handle);
        return error;
    }

    error = input_open_device(handle);
    if (error) {
        input_unregister_handle(handle);
        kfree(handle);
        return error;
    }

    return 0;
}

static void ckos_panic_disconnect(struct input_handle *handle)
{
    input_close_device(handle);
    input_unregister_handle(handle);
    kfree(handle);
}

static const struct input_device_id ckos_panic_ids[] = {
    {
        .flags = INPUT_DEVICE_ID_MATCH_EVBIT,
        .evbit = { BIT_MASK(EV_KEY) },
    },
    { }
};

MODULE_DEVICE_TABLE(input, ckos_panic_ids);

static struct input_handler ckos_panic_handler = {
    .event = ckos_panic_event,
    .connect = ckos_panic_connect,
    .disconnect = ckos_panic_disconnect,
    .name = "ckos-panic-controller",
    .id_table = ckos_panic_ids,
};

static int __init ckos_panic_init(void)
{
    pr_info("CookieOS: Panic controller initialized\n");
    pr_info("CookieOS: Shortcut: Ctrl+F5+F5\n");

    return input_register_handler(&ckos_panic_handler);
}

early_initcall(ckos_panic_init);