/*
 * Copyright (c) 2018 Luis R. Rodriguez <mcgrof@kernel.org>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it would be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write the Free Software Foundation,
 * Inc.,  51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include "xfs_mkfs_common.h"
#include "xfs_mkfs_config.h"

#define CONFIG_MAX_KEY		1024
#define CONFIG_MAX_VALUE	PATH_MAX
#define CONFIG_MAX_BUFFER	CONFIG_MAX_KEY + CONFIG_MAX_VALUE + 3

/*
 * Enums for each configuration option. All these currently match the CLI
 * parameters for now but this may change later, so we keep all this code
 * and definitions separate. The rules for configuration parameters may also
 * differ.
 */

enum {
	B_SIZE = 0,
	B_MAX_OPTS,
};

enum {
	D_AGCOUNT = 0,
	D_FILE,
	D_NAME,
	D_SIZE,
	D_SUNIT,
	D_SWIDTH,
	D_AGSIZE,
	D_SU,
	D_SW,
	D_SECTSIZE,
	D_NOALIGN,
	D_RTINHERIT,
	D_PROJINHERIT,
	D_EXTSZINHERIT,
	D_COWEXTSIZE,
	D_MAX_OPTS,
};

enum {
	I_ALIGN = 0,
	I_MAXPCT,
	I_PERBLOCK,
	I_SIZE,
	I_ATTR,
	I_PROJID32BIT,
	I_SPINODES,
	I_MAX_OPTS,
};

enum {
	L_AGNUM = 0,
	L_INTERNAL,
	L_SIZE,
	L_VERSION,
	L_SUNIT,
	L_SU,
	L_DEV,
	L_SECTSIZE,
	L_FILE,
	L_NAME,
	L_LAZYSBCNTR,
	L_MAX_OPTS,
};

enum {
	N_SIZE = 0,
	N_VERSION,
	N_FTYPE,
	N_MAX_OPTS,
};

enum {
	R_EXTSIZE = 0,
	R_SIZE,
	R_DEV,
	R_FILE,
	R_NAME,
	R_NOALIGN,
	R_MAX_OPTS,
};

enum {
	S_SIZE = 0,
	S_SECTSIZE,
	S_MAX_OPTS,
};

enum {
	M_CRC = 0,
	M_FINOBT,
	M_UUID,
	M_RMAPBT,
	M_REFLINK,
	M_MAX_OPTS,
};

/* Just define the max options array size manually right now */
#define MAX_SUBOPTS	D_MAX_OPTS

enum mkfs_config_section {
	MKFS_CONFIG_SECTION_BLOCK = 0,
	MKFS_CONFIG_SECTION_DATA,
	MKFS_CONFIG_SECTION_INODE,
	MKFS_CONFIG_SECTION_LOG,
	MKFS_CONFIG_SECTION_METADATA,
	MKFS_CONFIG_SECTION_NAMING,
	MKFS_CONFIG_SECTION_RTDEV,
	MKFS_CONFIG_SECTION_SECTOR,

	MKFS_CONFIG_SECTION_INVALID,
};

struct opt_params {
	const enum mkfs_config_section section;
	const char	*subopts[MAX_SUBOPTS];
};

extern struct opt_params config_sopts;

struct opt_params config_bopts = {
	.section = 'b',
	.subopts = {
		[B_SIZE] = "size",
	},
};

struct opt_params config_dopts = {
	.section = 'd',
	.subopts = {
		[D_AGCOUNT] = "agcount",
		[D_FILE] = "file",
		[D_NAME] = "name",
		[D_SIZE] = "size",
		[D_SUNIT] = "sunit",
		[D_SWIDTH] = "swidth",
		[D_AGSIZE] = "agsize",
		[D_SU] = "su",
		[D_SW] = "sw",
		[D_SECTSIZE] = "sectsize",
		[D_NOALIGN] = "noalign",
		[D_RTINHERIT] = "rtinherit",
		[D_PROJINHERIT] = "projinherit",
		[D_EXTSZINHERIT] = "extszinherit",
		[D_COWEXTSIZE] = "cowextsize",
	},
};

struct opt_params config_iopts = {
	.section = 'i',
	.subopts = {
		[I_ALIGN] = "align",
		[I_MAXPCT] = "maxpct",
		[I_PERBLOCK] = "perblock",
		[I_SIZE] = "size",
		[I_ATTR] = "attr",
		[I_PROJID32BIT] = "projid32bit",
		[I_SPINODES] = "sparse",
	},
};

struct opt_params config_lopts = {
	.section = 'l',
	.subopts = {
		[L_AGNUM] = "agnum",
		[L_INTERNAL] = "internal",
		[L_SIZE] = "size",
		[L_VERSION] = "version",
		[L_SUNIT] = "sunit",
		[L_SU] = "su",
		[L_DEV] = "logdev",
		[L_SECTSIZE] = "sectsize",
		[L_FILE] = "file",
		[L_NAME] = "name",
		[L_LAZYSBCNTR] = "lazy-count",
	},
};

struct opt_params config_nopts = {
	.section = 'n',
	.subopts = {
		[N_SIZE] = "size",
		[N_VERSION] = "version",
		[N_FTYPE] = "ftype",
	},
};

struct opt_params config_ropts = {
	.section = 'r',
	.subopts = {
		[R_EXTSIZE] = "extsize",
		[R_SIZE] = "size",
		[R_DEV] = "rtdev",
		[R_FILE] = "file",
		[R_NAME] = "name",
		[R_NOALIGN] = "noalign",
	},
};

struct opt_params config_sopts = {
	.section = 's',
	.subopts = {
		[S_SIZE] = "size",
		[S_SECTSIZE] = "sectsize",
	},
};

struct opt_params config_mopts = {
	.section = 'm',
	.subopts = {
		[M_CRC] = "crc",
		[M_FINOBT] = "finobt",
		[M_UUID] = "uuid",
		[M_RMAPBT] = "rmapbt",
		[M_REFLINK] = "reflink",
	},
};

const char *default_type_str(enum default_params_type type)
{
	switch (type) {
	case DEFAULTS_BUILTIN:
		return _("package built-in definitions");
	case DEFAULTS_CONFIG:
		return _("default configuration system file");
	case DEFAULTS_ENVIRONMENT_CONFIG:
		return _("custom configuration file set by environment");
	case DEFAULTS_TYPE_CONFIG:
		return _("custom configuration type file");
	}
	return _("Unkown\n");
}

static int block_config_parser(struct mkfs_default_params *dft, int subopt,
			       bool value)
{
	return -EINVAL;
}

static int data_config_parser(struct mkfs_default_params *dft, int subopt,
			      bool value)
{
	switch (subopt) {
	case D_NOALIGN:
		dft->sb_feat.nodalign = value;
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static int inode_config_parser(struct mkfs_default_params *dft, int subopt,
			       bool value)
{
	switch (subopt) {
	case I_ALIGN:
		dft->sb_feat.inode_align = value;
		break;
	case I_PROJID32BIT:
		dft->sb_feat.projid32bit = value;
		break;
	case I_SPINODES:
		dft->sb_feat.spinodes = value;
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static int log_config_parser(struct mkfs_default_params *dft, int subopt,
			     bool value)
{
	switch (subopt) {
	case L_LAZYSBCNTR:
		dft->sb_feat.lazy_sb_counters = value;
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static int meta_config_parser(struct mkfs_default_params *dft, int subopt,
			      bool value)
{
	switch (subopt) {
	case M_CRC:
		dft->sb_feat.crcs_enabled = value;
		if (dft->sb_feat.crcs_enabled)
			dft->sb_feat.dirftype = true;
		break;
	case M_FINOBT:
		dft->sb_feat.finobt = value;
		break;
	case M_RMAPBT:
		dft->sb_feat.rmapbt = value;
		break;
	case M_REFLINK:
		dft->sb_feat.reflink = value;
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static int naming_config_parser(struct mkfs_default_params *dft, int subopt,
				bool value)
{
	switch (subopt) {
	case N_FTYPE:
		dft->sb_feat.dirftype = value;
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static int rtdev_config_parser(struct mkfs_default_params *dft, int subopt,
			       bool value)
{
	switch (subopt) {
	case R_NOALIGN:
		dft->sb_feat.nortalign = value;
		break;
	default:
		return -EINVAL;
	}
	return 0;
}

static int sector_config_parser(struct mkfs_default_params *dft, int subopt,
				bool value)
{
	return -EINVAL;
}

struct config_subopts {
	enum mkfs_config_section	section;
	struct opt_params		*opts;
	int (*config_parser)(struct mkfs_default_params *dft,
			     int subop, bool value);
} config_subopt_tab[] = {
	{ MKFS_CONFIG_SECTION_BLOCK, &config_bopts, block_config_parser },
	{ MKFS_CONFIG_SECTION_DATA, &config_dopts, data_config_parser },
	{ MKFS_CONFIG_SECTION_INODE, &config_iopts, inode_config_parser },
	{ MKFS_CONFIG_SECTION_LOG, &config_lopts, log_config_parser },
	{ MKFS_CONFIG_SECTION_METADATA, &config_mopts, meta_config_parser },
	{ MKFS_CONFIG_SECTION_NAMING, &config_nopts, naming_config_parser },
	{ MKFS_CONFIG_SECTION_RTDEV, &config_ropts, rtdev_config_parser },
	{ MKFS_CONFIG_SECTION_SECTOR, &config_sopts, sector_config_parser },
	{ '\0', NULL },
};

static int
parse_config_subopts(
	enum mkfs_config_section	section,
	bool				value,
	char				*line,
	struct mkfs_default_params	*dft)
{
	struct config_subopts *sop = &config_subopt_tab[0];
	char	**subopts = (char **)sop->opts->subopts;
	int	subopt;
	char *val;

	while (sop->opts) {
		if (sop->section == section)
			break;
		sop++;
	}

	/* should never happen */
	if (!sop->opts)
		return -EINVAL;

	subopts = (char **)sop->opts->subopts;
	subopt = getsubopt(&line, subopts, &val);
	return (sop->config_parser)(dft, subopt, value);
}

static enum mkfs_config_section get_config_section(const char *buffer)
{
	if (strncmp("block", buffer, 5) == 0)
		return MKFS_CONFIG_SECTION_BLOCK;
	if (strncmp("data", buffer, 4) == 0)
		return MKFS_CONFIG_SECTION_DATA;
	if (strncmp("inode", buffer, 5) == 0)
		return MKFS_CONFIG_SECTION_INODE;
	if (strncmp("log", buffer, 3) == 0)
		return MKFS_CONFIG_SECTION_LOG;
	if (strncmp("metadata", buffer, 8) == 0)
		return MKFS_CONFIG_SECTION_METADATA;
	if (strncmp("naming", buffer, 6) == 0)
		return MKFS_CONFIG_SECTION_NAMING;
	if (strncmp("rtdev", buffer, 5) == 0)
		return MKFS_CONFIG_SECTION_RTDEV;
	if (strncmp("sector", buffer, 6) == 0)
		return MKFS_CONFIG_SECTION_SECTOR;

	return MKFS_CONFIG_SECTION_INVALID;
}

static int mkfs_check_config_file_limits(const char *filename,
					 const struct stat *sb,
					 unsigned int max_entries)
{
	unsigned long long size_limit;

	size_limit = CONFIG_MAX_BUFFER * max_entries;

	/*
	 * Detect wrap around -- if max_entries * size_limit goves over
	 * unsigned long long we detect that there. Note some libraries,
	 * like libiniconfig, only groks max INT_MAX entries anyway, so
	 * if we ever use a library for parsing we'd be restricted to that
	 * limit.
	 */
	if (size_limit < max_entries || max_entries > INT_MAX)
		return -E2BIG;

	if (sb->st_size > size_limit) {
		fprintf(stderr,
			"File %s is too big! File size limit: %llu\n",
			filename, size_limit);
		return -E2BIG;
	}

	return 0;
}

enum parse_line_type {
	PARSE_COMMENT = 0,
	PARSE_SECTION,
	PARSE_TAG_VALUE,
	PARSE_INVALID,
	PARSE_EOF,
};

static int parse_line_section(const char *line, char *tag)
{
	return sscanf(line, " [%[^]]s]", tag);
}

static int parse_line_tag_value(const char *line, char *tag,
				unsigned int *value)
{
	return sscanf(line, " %[^ \t=]"
		      " = "
		      "%u ",
		      tag, value);
}

static enum parse_line_type parse_get_line_type(const char *line, char *tag,
						bool *value)
{
	int ret;
	unsigned int uint_value;

	memset(tag, 0, 80);

	if (strlen(line) < 2)
		return PARSE_INVALID;

	if (line[0] == '#')
		return PARSE_COMMENT;

	ret = parse_line_section(line, tag);
	if (ret == 1)
		return  PARSE_SECTION;

	if (ret == EOF)
		return PARSE_EOF;

	ret = parse_line_tag_value(line, tag, &uint_value);
	if (ret == 2) {
		if (uint_value != 1 && uint_value != 0)
			return -EINVAL;

		*value = !!uint_value;

		return PARSE_TAG_VALUE;
	}

	if (ret == EOF)
		return PARSE_EOF;

	return PARSE_INVALID;
}

int parse_config_init(struct mkfs_default_params *dft)
{
	int ret;
	FILE *fp;
	struct stat sp;
	unsigned int num_subopts_sections = sizeof(config_subopt_tab) /
					    sizeof(struct config_subopts) - 1;
	char *p;
	char line[80], tag[80];
	bool value;
	enum parse_line_type parse_type;
	enum mkfs_config_section section = MKFS_CONFIG_SECTION_INVALID;

	fp = fopen(dft->config_file, "r");
	if (!fp) {
		if (dft->type != DEFAULTS_BUILTIN) {
			fprintf(stderr, _("could not open config file: %s\n"),
				dft->config_file);
			ret = -ENOENT;
		} else
			ret = 0;
		return ret;
	}

	/*
	 * If we found a file without it being specified on the command line,
	 * it would be the default configuration file.
	 */
	if (dft->type == DEFAULTS_BUILTIN)
		dft->type = DEFAULTS_CONFIG;

	ret = stat(dft->config_file, &sp);
	if (ret) {
		if (dft->type != DEFAULTS_BUILTIN)
			fprintf(stderr, _("could not stat() config file: %s: %s\n"),
				dft->config_file, strerror(ret));
		return ret;
	}

	if (!sp.st_size)
		return 0;

	ret = mkfs_check_config_file_limits(dft->config_file, &sp,
					    num_subopts_sections);
	if (ret)
		return ret;

	while (!feof(fp)) {
		p = fgets(line, sizeof(line), fp);
		if (!p)
			continue;

		parse_type = parse_get_line_type(line, tag, &value);

		switch (parse_type) {
		case PARSE_COMMENT:
		case PARSE_INVALID:
		case PARSE_EOF:
			break;
		case PARSE_SECTION:
			section = get_config_section(tag);
			if (!section) {
				fprintf(stderr, _("Invalid section: %s\n"),
						tag);
				return -EINVAL;
			}
			break;
		case PARSE_TAG_VALUE:
			/* Trims white spaces */
			snprintf(line, sizeof(line), "%s=%u", tag, value);
			ret = parse_config_subopts(section, value, line, dft);
			if (ret) {
				fprintf(stderr, _("Error parsine line: %s\n"),
						line);
				return ret;
			}
			break;
		}
	}

	return 0;
}
