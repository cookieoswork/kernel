// SPDX-License-Identifier: GPL-2.0
/*
 * SMFS - Simple Modular File System
 *
 * Directory Operations
 * Copyright (C) CookieOS Developers
 */

#include <linux/fs.h>
#include <linux/namei.h>
#include <linux/pagemap.h>
#include <linux/iversion.h>

#include "smfs.h"

static struct inode *smfs_get_inode(struct inode *dir, umode_t mode)
{
    struct inode *inode;

    inode = new_inode(dir->i_sb);
    if (!inode)
        return NULL;

    inode->i_ino = get_next_ino();

    inode_init_owner(&nop_mnt_idmap, inode, dir, mode);

    switch (mode & S_IFMT) {
    case S_IFDIR:
        inode->i_op = &smfs_dir_inode_operations;
        inode->i_fop = &simple_dir_operations;
        inc_nlink(inode);
        break;

    case S_IFREG:
        inode->i_fop = &smfs_file_operations;
        break;

    default:
        iput(inode);
        return NULL;
    }

    return inode;
}

static int smfs_create(const struct mnt_idmap *idmap,
                       struct inode *dir,
                       struct dentry *dentry,
                       umode_t mode)
{
    struct inode *inode;

    inode = smfs_get_inode(dir, mode | S_IFREG);
    if (!inode)
        return -ENOSPC;

    d_instantiate(dentry, inode);
    dget(dentry);

    return 0;
}

static struct dentry *smfs_mkdir(const struct mnt_idmap *idmap,
                                 struct inode *dir,
                                 struct dentry *dentry,
                                 umode_t mode)
{
    struct inode *inode;

    inode = smfs_get_inode(dir, mode | S_IFDIR);
    if (!inode)
        return ERR_PTR(-ENOSPC);

    inc_nlink(dir);

    d_instantiate(dentry, inode);
    dget(dentry);

    return NULL;
}

static struct dentry *smfs_lookup(struct inode *dir,
                                  struct dentry *dentry,
                                  unsigned int flags)
{
    return simple_lookup(dir, dentry, flags);
}

static int smfs_unlink(struct inode *dir,
                       struct dentry *dentry)
{
    return simple_unlink(dir, dentry);
}

static int smfs_rmdir(struct inode *dir,
                      struct dentry *dentry)
{
    return simple_rmdir(dir, dentry);
}

const struct inode_operations smfs_dir_inode_operations = {
    .lookup = smfs_lookup,
    .create = smfs_create,
    .mkdir = smfs_mkdir,
    .unlink = smfs_unlink,
    .rmdir = smfs_rmdir,
};