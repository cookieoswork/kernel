// SPDX-License-Identifier: GPL-2.0
/*
 * SMFS - Simple Modular File System
 *
 * File Operations
 * Copyright (C) CookieOS Developers
 */

#include <linux/fs.h>
#include <linux/mm.h>
#include <linux/pagemap.h>
#include <linux/uio.h>
#include "smfs.h"

static ssize_t smfs_read_iter(struct kiocb *iocb,
                              struct iov_iter *to)
{
    return generic_file_read_iter(iocb, to);
}

static ssize_t smfs_write_iter(struct kiocb *iocb,
                               struct iov_iter *from)
{
    return generic_file_write_iter(iocb, from);
}

static loff_t smfs_llseek(struct file *file,
                          loff_t offset,
                          int whence)
{
    return generic_file_llseek(file, offset, whence);
}

const struct file_operations smfs_file_operations = {
    .owner = THIS_MODULE,
    .read_iter = smfs_read_iter,
    .write_iter = smfs_write_iter,
    .llseek = smfs_llseek,
};