/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 14:46:54 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>

static int	ms_is_dir(const char *path)
{
	struct stat	st;

	if (stat(path, &st) != 0)
		return (0);
	if (S_ISDIR(st.st_mode))
		return (1);
	return (0);
}

int	ms_has_slash(const char *s)
{
	if (ms_strchr(s, '/') != NULL)
		return (1);
	return (0);
}

char	*ms_dir_dup(const char *path, size_t start, size_t end)
{
	if (end == start)
		return (ms_strdup("."));
	return (ms_strndup(path + start, end - start));
}

char	*ms_try_path(const char *dir, const char *name, int *perm)
{
	char	*cand;

	cand = ms_strjoin3(dir, "/", name);
	if (cand == NULL)
		return (NULL);
	if (access(cand, F_OK) == 0 && ms_is_dir(cand) == 1)
	{
		free(cand);
		return (NULL);
	}
	if (access(cand, X_OK) == 0)
		return (cand);
	if (access(cand, F_OK) == 0 && perm != NULL)
		*perm = 1;
	free(cand);
	return (NULL);
}

char	*ms_check_direct(const char *name, int *st)
{
	struct stat	sb;

	if (stat(name, &sb) != 0)
	{
		if (errno == ENOTDIR)
			*st = 201;
		else
			*st = 200;
		return (NULL);
	}
	if (S_ISDIR(sb.st_mode))
	{
		*st = 202;
		return (NULL);
	}
	if (access(name, X_OK) != 0)
	{
		*st = 126;
		return (NULL);
	}
	return (ms_strdup(name));
}
