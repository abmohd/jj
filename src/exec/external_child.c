/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   external_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qabdel-r <qabdel-r@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/03/10 17:33:54 by qabdel-r         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

static void	exit_not_found(t_shell *sh, const char *cmd)
{
	ms_putstr_fd("minishell: ", 2);
	ms_putstr_fd(cmd, 2);
	ms_putendl_fd(": command not found", 2);
	ms_shell_cleanup_child(sh);
	exit(127);
}

static void	exit_perm(t_shell *sh, const char *cmd)
{
	ms_putstr_fd("minishell: ", 2);
	ms_putstr_fd(cmd, 2);
	ms_putendl_fd(": Permission denied", 2);
	ms_shell_cleanup_child(sh);
	exit(126);
}

static void	handle_resolve_err(t_shell *sh, const char *cmd, int st)
{
	if (st == 126)
		exit_perm(sh, cmd);
	if (st == 127)
		exit_not_found(sh, cmd);
	ms_shell_cleanup_child(sh);
	exit(1);
}

static void	do_execve(t_shell *sh, char *path, char **argv, char **envp)
{
	execve(path, argv, envp);
	perror(argv[0]);
	ms_envp_free(envp);
	free(path);
	if (errno == EACCES)
	{
		ms_shell_cleanup_child(sh);
		exit(126);
	}
	if (errno == ENOENT)
	{
		ms_shell_cleanup_child(sh);
		exit(127);
	}
	ms_shell_cleanup_child(sh);
	exit(1);
}

void	ms_exec_external_in_child(t_shell *sh, char **argv)
{
	char	*path;
	char	**envp;
	int		st;

	st = 0;
	path = ms_resolve_cmd(sh, argv[0], &st);
	if (path == NULL)
		handle_resolve_err(sh, argv[0], st);
	envp = ms_env_to_envp(sh->env);
	if (envp == NULL)
	{
		ms_shell_cleanup_child(sh);
		exit(1);
	}
	do_execve(sh, path, argv, envp);
}
