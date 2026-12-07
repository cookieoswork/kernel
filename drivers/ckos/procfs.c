#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/utsname.h>

#define CKOS_PROC_DIR "ckos"
#define CKOS_SYSINFO  "sysinfo"

static struct proc_dir_entry *ckos_proc_dir;

static int ckos_sysinfo_show(struct seq_file *m, void *v)
{
    const struct new_utsname *uts = &init_uts_ns.name;

    seq_printf(m, "CookieOS System Information\n");
    seq_printf(m, "===========================\n");

    seq_printf(m, "OS:           %s\n", uts->sysname);
    seq_printf(m, "Hostname:     %s\n", uts->nodename);
    seq_printf(m, "Kernel:       %s\n", uts->release);
    seq_printf(m, "Build:        %s\n", uts->version);
    seq_printf(m, "Architecture: %s\n", uts->machine);

    return 0;
}

static int ckos_sysinfo_open(struct inode *inode, struct file *file)
{
    return single_open(file, ckos_sysinfo_show, NULL);
}

static const struct proc_ops ckos_sysinfo_ops = {
    .proc_open    = ckos_sysinfo_open,
    .proc_read    = seq_read,
    .proc_lseek   = seq_lseek,
    .proc_release = single_release,
};

static int __init ckos_procfs_init(void)
{
    struct proc_dir_entry *entry;

    ckos_proc_dir = proc_mkdir(CKOS_PROC_DIR, NULL);
    if (!ckos_proc_dir) {
        pr_err("ckos-procfs: failed to create /proc/ckos\n");
        return -ENOMEM;
    }

    entry = proc_create(
        CKOS_SYSINFO,
        0444,
        ckos_proc_dir,
        &ckos_sysinfo_ops
    );

    if (!entry) {
        pr_err("ckos-procfs: failed to create /proc/ckos/sysinfo\n");
        remove_proc_entry(CKOS_PROC_DIR, NULL);
        return -ENOMEM;
    }

    pr_info("ckos-procfs: registered /proc/ckos/sysinfo\n");

    return 0;
}

late_initcall(ckos_procfs_init);
