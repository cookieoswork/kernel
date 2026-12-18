/* SPDX-License-Identifier: GPL-2.0 */
/*
 * SMFS - Simple Modular File System
 *
 * Copyright (C) CookieOS Developers
 */

#ifndef _SMFS_H
#define _SMFS_H

#include <linux/fs.h>

extern const struct file_operations smfs_file_operations;
extern const struct inode_operations smfs_dir_inode_operations;


#endif /* _SMFS_H */