#ifndef _XFS_MKFS_COMMON_H
#define _XFS_MKFS_COMMON_H

#include "libxfs.h"

#include <ctype.h>

struct fsxattr;

/*
 * Shared superblock configuration options
 *
 * These options provide shared configuration tunables for the filesystem
 * superblock. There are three possible sources for these options set, each
 * source can overriding the later source:
 *
 * 	o built-in defaults
 * 	o configuration file (XXX)
 * 	o command line
 *
 * These values are not used directly - they are inputs into the mkfs geometry
 * validation.
 */
struct sb_feat_args {
	int	log_version;
	int	attr_version;
	int	dir_version;
	bool	inode_align;		/* XFS_SB_VERSION_ALIGNBIT */
	bool	nci;			/* XFS_SB_VERSION_BORGBIT */
	bool	lazy_sb_counters;	/* XFS_SB_VERSION2_LAZYSBCOUNTBIT */
	bool	parent_pointers;	/* XFS_SB_VERSION2_PARENTBIT */
	bool	projid32bit;		/* XFS_SB_VERSION2_PROJID32BIT */
	bool	crcs_enabled;		/* XFS_SB_VERSION2_CRCBIT */
	bool	dirftype;		/* XFS_SB_VERSION2_FTYPE */
	bool	finobt;			/* XFS_SB_FEAT_RO_COMPAT_FINOBT */
	bool	spinodes;		/* XFS_SB_FEAT_INCOMPAT_SPINODES */
	bool	rmapbt;			/* XFS_SB_FEAT_RO_COMPAT_RMAPBT */
	bool	reflink;		/* XFS_SB_FEAT_RO_COMPAT_REFLINK */
	bool	nodalign;
	bool	nortalign;
};

/*
 * File configuration type settings
 *
 * These are the different possibilities by which you can end up parsing
 * default settings with. DEFAULTS_BUILTIN indicates there was no configuration
 * file parsed and we are using the built-in defaults on this code.
 * DEFAULTS_CONFIG means the default configuration file was found and used.
 * DEFAULTS_TYPE_CONFIG means the user asked for a custom configuration type
 * and it was used, this means the default directory for mkfs.xfs
 * configuration files was used to look for the type specified. If you need
 * to override the default mkfs.xfs directory for configuration file you can
 * use the MKFS_XFS_CONFIG environment variable to set the absolute path to
 * your custom configuration file, when this is set the type is set to
 * DEFAULTS_ENVIRONMENT_CONFIG.
 */
enum default_params_type {
	DEFAULTS_BUILTIN = 0,
	DEFAULTS_CONFIG,
	DEFAULTS_ENVIRONMENT_CONFIG,
	DEFAULTS_TYPE_CONFIG,
};

/*
 * Default filesystem features and configuration values
 *
 * This structure contains the default mkfs values that are to be used when
 * a user does not specify the option on the command line. We do not use these
 * values directly - they are inputs to the mkfs geometry validation and
 * calculations.
 */
struct mkfs_default_params {
	enum default_params_type type; /* where the defaults came from */
	const char *config_file;

	int	sectorsize;
	int	blocksize;

	/* feature flags that are set */
	struct sb_feat_args	sb_feat;

	/* root inode characteristics */
	struct fsxattr		fsx;
};

#endif /* _XFS_MKFS_COMMON_H */
