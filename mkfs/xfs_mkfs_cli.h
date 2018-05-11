#ifndef _XFS_MKFS_CLI_H
#define _XFS_MKFS_CLI_H

#include "xfs_mkfs_common.h"

/*
 * Options configured on the command line.
 *
 * This stores all the specific config parameters the user sets on the command
 * line.  We don't keep flags to indicate what parameters are set - if we need
 * to check if an option was set on the command line, we check the relevant
 * entry in the option table which records whether it was specified in the
 * .seen and .str_seen variables in the table.
 *
 * Some parameters are stored as strings for post-parsing after their dependent
 * options have been resolved (e.g. block size and sector size have been parsed
 * and validated).
 *
 * This allows us to check that values have been set without needing separate
 * flags for each value, and hence avoids needing to record and check for each
 * specific option that can set the value later on in the code. In the cases
 * where we don't have a cli_params structure around, the function cli_opt_set()
 * function can be used.
 */
struct cli_params {
	int	sectorsize;
	int	blocksize;

	/* parameters that depend on sector/block size being validated. */
	char	*dsize;
	char	*agsize;
	char	*dsu;
	char	*dirblocksize;
	char	*logsize;
	char	*lsu;
	char	*rtextsize;
	char	*rtsize;

	/* parameters where 0 is a valid CLI value */
	int	dsunit;
	int	dswidth;
	int	dsw;
	int64_t	logagno;
	int	loginternal;
	int	lsunit;

	/* parameters where 0 is not a valid value */
	int64_t	agcount;
	int	inodesize;
	int	inopblock;
	int	imaxpct;
	int	lsectorsize;
	uuid_t	uuid;

	/* feature flags that are set */
	struct sb_feat_args	sb_feat;

	/* root inode characteristics */
	struct fsxattr		fsx;

	/* libxfs device setup */
	struct libxfs_xinit	*xi;
};

#endif /* _XFS_MKFS_CLI_H */
