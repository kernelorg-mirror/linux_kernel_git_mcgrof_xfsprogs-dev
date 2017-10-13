/*
 * Copyright (c) 2018 Luis R. Rodriguez <mcgrof@kernel.org>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it would be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write the Free Software Foundation,
 * Inc.,  51 Franklin St, Fifth Floor, Boston, MA  02110-1301, USA.
 */

#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>

#include "libxfs.h"
#include "config.h"

/*
 * Enums for each configuration option. All these currently match the CLI
 * parameters for now but this may change later, so we keep all this code
 * and definitions separate. The rules for configuration parameters may also
 * differ.
 *
 * We only provide definitions for what we currently support parsing.
 */

enum data_subopts {
	D_NOALIGN = 0,
};

enum inode_subopts {
	I_ALIGN = 0,
	I_PROJID32BIT,
	I_SPINODES,
};

enum log_subopts {
	L_LAZYSBCNTR = 0,
};

enum metadata_subopts {
	M_CRC = 0,
	M_FINOBT,
	M_RMAPBT,
	M_REFLINK,
};

enum naming_subopts {
	N_FTYPE = 0,
};

enum rtdev_subopts {
	R_NOALIGN = 0,
};

/* Just define the max options array size manually right now */
#define MAX_SUBOPTS	4

static int
data_config_parser(
	struct mkfs_default_params	*dft,
	int				psubopt,
	uint64_t			value)
{
	enum data_subopts	subopt = psubopt;

	switch (subopt) {
	case D_NOALIGN:
		dft->sb_feat.nodalign = value;
		return 0;
	}
	return EINVAL;
}

static int
inode_config_parser(
	struct mkfs_default_params	*dft,
	int				psubopt,
	uint64_t			value)
{
	enum inode_subopts	subopt = psubopt;

	switch (subopt) {
	case I_ALIGN:
		dft->sb_feat.inode_align = value;
		return 0;
	case I_PROJID32BIT:
		dft->sb_feat.projid32bit = value;
		return 0;
	case I_SPINODES:
		dft->sb_feat.spinodes = value;
		return 0;
	}
	return EINVAL;
}

static int
log_config_parser(
	struct mkfs_default_params	*dft,
	int				psubopt,
	uint64_t			value)
{
	enum log_subopts	subopt = psubopt;

	switch (subopt) {
	case L_LAZYSBCNTR:
		dft->sb_feat.lazy_sb_counters = value;
		return 0;
	}
	return EINVAL;
}

static int
metadata_config_parser(
	struct mkfs_default_params	*dft,
	int				psubopt,
	uint64_t			value)
{
	enum metadata_subopts	subopt = psubopt;

	switch (subopt) {
	case M_CRC:
		dft->sb_feat.crcs_enabled = value;
		if (dft->sb_feat.crcs_enabled)
			dft->sb_feat.dirftype = true;
		return 0;
	case M_FINOBT:
		dft->sb_feat.finobt = value;
		return 0;
	case M_RMAPBT:
		dft->sb_feat.rmapbt = value;
		return 0;
	case M_REFLINK:
		dft->sb_feat.reflink = value;
		return 0;
	}
	return EINVAL;
}

static int
naming_config_parser(
	struct mkfs_default_params	*dft,
	int				psubopt,
	uint64_t			value)
{
	enum naming_subopts	subopt = psubopt;

	switch (subopt) {
	case N_FTYPE:
		dft->sb_feat.dirftype = value;
		return 0;
	}
	return EINVAL;
}

static int
rtdev_config_parser(
	struct mkfs_default_params	*dft,
	int				psubopt,
	uint64_t			value)
{
	enum rtdev_subopts	subopt = psubopt;

	switch (subopt) {
	case R_NOALIGN:
		dft->sb_feat.nortalign = value;
		return 0;
	}
	return EINVAL;
}

struct confopts {
	const char		*name;
	const char		*subopts[MAX_SUBOPTS];
	int			(*parser)(struct mkfs_default_params *dft,
					  int psubopt, uint64_t value);
	bool			seen;
} confopts_tab[] = {
	{
		.name = "data",
		.subopts = {
			[D_NOALIGN] = "noalign",
		},
		.parser = data_config_parser,
	},
	{
		.name = "inode",
		.subopts = {
			[I_ALIGN] = "align",
			[I_PROJID32BIT] = "projid32bit",
			[I_SPINODES] = "sparse",
		},
		.parser = inode_config_parser,
	},
	{
		.name = "log",
		.subopts = {
			[L_LAZYSBCNTR] = "lazy-count",
		},
		.parser = log_config_parser,
	},
	{
		.name = "naming",
		.subopts = {
			[N_FTYPE] = "ftype",
		},
		.parser = naming_config_parser,
	},
	{
		.name = "rtdev",
		.subopts = {
			[R_NOALIGN] = "noalign",
		},
		.parser = rtdev_config_parser,
	},
	{
		.name = "metadata",
		.subopts = {
			[M_CRC] = "crc",
			[M_FINOBT] = "finobt",
			[M_RMAPBT] = "rmapbt",
			[M_REFLINK] = "reflink",
		},
		.parser = metadata_config_parser,
	},
};

static struct confopts *
get_confopts(
	const char	*section)
{
	unsigned int	i;
	struct confopts	*opts;

	for (i=0; i < ARRAY_SIZE(confopts_tab); i++) {
		opts = &confopts_tab[i];
		if (!opts)
			return NULL;
		if (strcmp(opts->name, section) == 0) {
			if (opts->seen) {
				fprintf(stderr, _("Section '%s' respecified\n"),
						section);
				return NULL;
			}
			opts->seen = true;
			return opts;
		}
	}
	return NULL;
}

enum parse_line_type {
	PARSE_COMMENT = 0,
	PARSE_EMPTY,
	PARSE_SECTION,
	PARSE_TAG_VALUE,
	PARSE_INVALID,
	PARSE_EOF,
};

static bool
isempty(
	const char	*line,
	ssize_t		linelen)
{
	ssize_t		i = 0;
	char		p;

	while (i != linelen) {
		p = line[i];
		i++;

		/* tab or space */
		if (isblank(p))
			continue;
		else
			return false;
	}

	return true;
}

static bool
iscomment(
	const char	*line,
	ssize_t		linelen)
{
	ssize_t		i = 0;
	char		p;

	while (i != linelen) {
		p = line[i];
		i++;

		/* tab or space */
		if (isblank(p))
			continue;

		if (p == '#')
			return true;

		return false;
	}

	return false;
}

static int
parse_line_section(
	const char	*line,
	char		**tag)
{
	return sscanf(line, " [%m[^]]]", tag);
}

static int
parse_line_tag_value(
	const char	*line,
	char		**tag,
	uint64_t	*value)
{
	return sscanf(line, " %m[^ \t=]"
		      " = "
		      "%lu ",
		      tag, value);
}

static enum parse_line_type
parse_get_line_type(
	const char	*line,
	ssize_t		linelen,
	char		**tag,
	uint64_t	*value)
{
	int		ret;
	uint64_t	u64_value;

	if (isempty(line, linelen))
		return PARSE_EMPTY;

	if (iscomment(line, linelen))
		return PARSE_COMMENT;

	ret = parse_line_section(line, tag);
	if (ret == 1)
		return  PARSE_SECTION;

	if (ret == EOF)
		return PARSE_EOF;

	ret = parse_line_tag_value(line, tag, &u64_value);
	if (ret == 2) {
		*value = u64_value;

		return PARSE_TAG_VALUE;
	}

	if (ret == EOF)
		return PARSE_EOF;

	return PARSE_INVALID;
}

static int
parse_config_stream(
	struct mkfs_default_params	*dft,
	const char 			*config_file,
	FILE				*fp)
{
	int				ret;
	char				*line = NULL;
	ssize_t				linelen;
	size_t				len = 0, lineno = 0;
	uint64_t			value;
	enum parse_line_type		parse_type;
	struct confopts			*confopt = NULL;
	int				subopt;

	while ((linelen = getline(&line, &len, fp)) != -1) {
		char *ignore_value;
		char *p, *tag = NULL;

		lineno++;

		/*
		 * tag is allocated for us by scanf(), it must freed only on any
		 * successful parse of a section or tag-value pair.
		 */
		parse_type = parse_get_line_type(line, linelen, &tag, &value);

		switch (parse_type) {
		case PARSE_EMPTY:
		case PARSE_COMMENT:
			/* Nothing tag to free for these */
			continue;
		case PARSE_EOF:
			break;
		case PARSE_INVALID:
			ret = EINVAL;
			fprintf(stderr, _("Invalid line %s:%zu : %s\n"),
					  config_file, lineno, line);
			goto out;
		case PARSE_SECTION:
			confopt = get_confopts(tag);
			if (!confopt) {
				ret = EINVAL;
				fprintf(stderr, _("Invalid section on line %s:%zu : %s\n"),
						config_file, lineno, tag);
				free(tag);
				goto out;
			}
			if (!confopt->subopts) {
				ret = EINVAL;
				fprintf(stderr, _("Section not yet supported on line %s:%zu : %s\n"),
						config_file, lineno, tag);
				free(tag);
				goto out;
			}
			free(tag);
			break;
		case PARSE_TAG_VALUE:
			if (!confopt) {
				ret = EINVAL;
				fprintf(stderr, _("No section specified yet on line %s:%zu : %s\n"),
						config_file, lineno, line);
				free(tag);
				goto out;
			}

			/*
			 * We re-use the line buffer allocated by getline(),
			 * however line must be kept pointing to its original
			 * value to free it later. A separate pointer is needed
			 * as getsubopt() will otherwise muck with the value
			 * passed.
			 */
			p = line;

			/*
			 * Trims white spaces. getsubopt() does not grok
			 * white space, it would fail otherwise.
			 */
			snprintf(p, len, "%s=%lu", tag, value);

			/* Not needed anymore */
			free(tag);

			/*
			 * We only use getsubopt() to validate the possible
			 * subopt, we already parsed the value and its already
			 * in a more preferred data type.
			 */
			subopt = getsubopt(&p, (char **) confopt->subopts,
					   &ignore_value);

			ret = confopt->parser(dft, subopt, value);
			if (ret) {
				fprintf(stderr, _("Error parsine line %s:%zu : %s\n"),
						config_file, lineno, line);
				goto out;
			}

			break;
		}
	}
out:
	/* We must free even if getline() failed */
	free(line);
	return ret;
}

static const char *conf_paths[] = {
	".",
	MKFS_XFS_CONF_DIR,
};

/*
 * If the file is not found -1 is returned and errno set. Otherwise
 * the file descriptor is returned.
 */
int
open_cli_config(
	char			*cli_config_file,
	char			**fpath)
{
	int			fd, len;
	char			*final_path = NULL;
	char			*relative_path= NULL;
	unsigned int		i;

	if (strlen(cli_config_file) > 2) {
		if (cli_config_file[0] == '.' && cli_config_file[1] == '/')
			final_path = cli_config_file;
		else if (cli_config_file[0] == '.' && cli_config_file[1] == '.')
			final_path = cli_config_file;
		else if (cli_config_file[0] == '/')
			final_path = cli_config_file;
		else
			relative_path = cli_config_file;
	} else if (strlen(cli_config_file) == 1) {
		if (cli_config_file[0] == '.' || cli_config_file[0] == '/') {
			errno = EINVAL;
			return -1;
		} else
			relative_path = cli_config_file;
	}

	if (final_path) {
		fd = open(final_path, O_RDONLY);
		if (fd >= 0)
			memcpy(*fpath, final_path, strlen(final_path));
		return fd;
	}

	/* We finally know the path is relative but just to be sure */
	if (!relative_path) {
		errno = ENXIO;
		return -1;
	}

	for (i = 0; i < ARRAY_SIZE(conf_paths); i++) {
		memset(*fpath, 0, PATH_MAX);
		/*
		 * For current directory evaluation, skip concatenating the
		 * ./ from the file passed. We only concatenate for the other
		 * paths we look up on.
		 */
		if (i == 0)
			memcpy(*fpath, relative_path, strlen(relative_path));
		else {
			len = snprintf(*fpath, PATH_MAX, "%s/%s", conf_paths[i],
				       relative_path);
			/* Indicates truncation */
			if (len >= PATH_MAX) {
				errno = ENAMETOOLONG;
				return -1;
			}
		}
		fd = open(*fpath, O_RDONLY);
		if (fd < 0)
			continue;
		return fd;
	}

	errno = ENOENT;
	return -1;
}

/*
 * This is only called *iff* there is a configuration file which we know we
 * *must* parse.
 *
 * If default_fd is set and is a valid file descriptor then the configuration
 * file passed is the system default configuraiton file, and we already know
 * it exists. If default_fd is not set we assume we've been passed a
 * configuration file from the command line and must it must exist, otherwise
 * we have to error out.
 */
int
parse_defaults_file(
	struct mkfs_default_params		*dft,
	int					default_fd,
	char					*config_file)
{
	char			*fpath;
	int			fd;
	FILE			*fp;
	int			ret;
	struct stat		sp;

	if (strlen(config_file) > PATH_MAX)
		return ENAMETOOLONG;

	fpath = malloc(PATH_MAX);
	if (!fpath)
		return ENOMEM;
	memset(fpath, 0, PATH_MAX);

	if (default_fd < 0) {
		fd = open_cli_config(config_file, &fpath);
		if (fd < 0) {
			free(fpath);
			return errno;
		}
	} else {
		fd = default_fd;
		memcpy(fpath, config_file, strlen(config_file));
	}

	/*
	 * At this point we know we have a valid file descriptor and have
	 * figured out the path to the file used on fpath. Get the file stream
	 * and do a bit of sanity checks before parsing the file.
	 */

	fp = fdopen(fd, "r");
	if (!fp) {
		ret = errno;
		fprintf(stderr, _("Unable to open stream for config file: %s : %s\n"),
				fpath, strerror(errno));
		goto out_close_fd;
	}

	ret = fstat(fd, &sp);
	if (ret) {
		ret = errno;
		fprintf(stderr, _("Could not fstat() config file: %s: %s\n"),
			fpath, strerror(errno));
		goto out;
	}

	if (S_ISDIR(sp.st_mode)) {
		ret = EBADF;
		fprintf(stderr, _("Config file is a directory: %s\n"), fpath);
		goto out;
	}

	/* Anything beyond 1 MiB is kind of silly right now */
	if (sp.st_size > 1 * 1024 * 1024) {
		ret = E2BIG;
		goto out;
	}

	ret = parse_config_stream(dft, config_file, fp);
	if (ret)
		goto out;

	printf(_("config-file=%s\n"), fpath);

out:
	fclose(fp);
out_close_fd:
	close(fd);
	free(fpath);
	return ret;
}
