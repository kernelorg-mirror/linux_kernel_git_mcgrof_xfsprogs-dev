#ifndef _XFS_MKFS_CONFIG_H
#define _XFS_MKFS_CONFIG_H

#include "xfs_mkfs_common.h"

#define MKFS_XFS_CONF_DIR      ROOT_SYSCONFDIR "/mkfs.xfs.d/"

const char *default_type_str(enum default_params_type type);
int parse_config_init(struct mkfs_default_params *dft);

#endif /* _XFS_MKFS_CONFIG_H */
