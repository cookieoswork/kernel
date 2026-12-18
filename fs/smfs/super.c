// SPDX-License-Identifier: GPL-2.0
/*
 * SMFS - Simple Modular File System
 *
 * SMFS Mini: RAM-backed implementation
 * Copyright (C) CookieOS Developers
 */

#include <linux/fs.h>
#include <linux/fs_context.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/pagemap.h>

#define SMFS_MAGIC 0x534D4653

static const struct tree_descr smfs_files[] = {
    { "" }
};

static int smfs_fill_super(struct super_block *sb,
                           struct fs_context *fc)
{
    int error;

    error = simple_fill_super(sb, SMFS_MAGIC, smfs_files);
    if (error)
        return error;

    sb->s_maxbytes = MAX_LFS_FILESIZE;
    sb->s_time_gran = 1;

    pr_info("SMFS: Mounted RAM-backed filesystem\n");

    return 0;
}

static int smfs_get_tree(struct fs_context *fc)
{
    return get_tree_nodev(fc, smfs_fill_super);
}

static const struct fs_context_operations smfs_context_ops = {
    .get_tree = smfs_get_tree,
};

static int smfs_init_fs_context(struct fs_context *fc)
{
    fc->ops = &smfs_context_ops;

    return 0;
}

static struct file_system_type smfs_fs_type = {
    .owner = THIS_MODULE,
    .name = "smfs",
    .init_fs_context = smfs_init_fs_context,
    .kill_sb = kill_anon_super,
};

static int __init smfs_init(void)
{
    int error;

    error = register_filesystem(&smfs_fs_type);
    if (error)
        return error;

    pr_info("SMFS: Filesystem registered\n");

    return 0;
}

static void __exit smfs_exit(void)
{
    unregister_filesystem(&smfs_fs_type);

    pr_info("SMFS: Filesystem unregistered\n");
}

module_init(smfs_init);
module_exit(smfs_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("CookieOS Developers");
MODULE_DESCRIPTION("SMFS RAM-backed filesystem");