#include <linux/init.h>
#include <linux/kernel.h>
#include "include/ckos.h"

int __init ckos_system_init(void)
{
    pr_info("ckos: CookieOS Workstation drivers initialized\n");
    return 0;
}