#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/utsname.h>
#include <linux/errno.h>

#define OSDATA_NAME "osdata"

static int osdata_show(struct seq_file *m, void *v)
{
    seq_printf(m, "OS: CookieOS Workstation\n");
    seq_printf(m, "Kernel: %s\n", init_uts_ns.name.sysname);
    seq_printf(m, "Release: %s\n", init_uts_ns.name.release);
    seq_printf(m, "Architecture: %s\n", init_uts_ns.name.machine);
    seq_printf(m, "Status: Running\n");

    return 0;
}

static int __init osdata_init(void)
{
    struct proc_dir_entry *entry;

    pr_info("osdata: Initializing /proc/%s\n", OSDATA_NAME);

    entry = proc_create_single(OSDATA_NAME, 0444, NULL,
                               osdata_show);

    if (!entry) {
        pr_err("osdata: Failed to create /proc/%s\n",
               OSDATA_NAME);
        return -ENOMEM;
    }

    pr_info("osdata: Created /proc/%s\n", OSDATA_NAME);

    return 0;
}

late_initcall(osdata_init);
