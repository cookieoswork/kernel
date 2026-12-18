/* SPDX-License-Identifier: GPL-2.0 */

#ifndef _CKOS_PROCFS_H
#define _CKOS_PROCFS_H

#include <linux/proc_fs.h>

extern struct proc_dir_entry *ckos_proc_root;

int ckos_proc_init(void);

#endif