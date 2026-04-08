/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   external_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 13:22:23 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

void	ms_reset_child_signals(void);
int		ms_wait_status(int w);
int		ms_handle_resolve_error(const char *cmd, int st);

static int	resolve_path(t_shell *sh, char **argv, char **path)
{
	int	st;

	st = 0;
	*path = ms_resolve_cmd(sh, argv[0], &st);
	if (*path != NULL)
		return (0);
	return (ms_handle_resolve_error(argv[0], st));
}

static void	child_exec_path(t_shell *sh, char *path, char **argv)
{
	char	**envp;
	int		code;

	envp = ms_env_to_envp(sh->env);
	if (envp == NULL)
	{
		free(path);
		ms_shell_cleanup_child(sh);
		exit(1);
	}
	execve(path, argv, envp);
	code = 1;
	if (errno == EACCES)
		code = 126;
	if (errno == ENOENT)
		code = 127;
	perror(argv[0]);
	ms_envp_free(envp);
	free(path);
	ms_shell_cleanup_child(sh);
	exit(code);
}

static int	wait_cmd(t_shell *sh, pid_t pid, char *path)
{
	int	w;

	waitpid(pid, &w, 0);
	ms_jobctl_set_fg(sh, sh->pgid);
	free(path);
	ms_setup_signals();
	return (ms_wait_status(w));
}

static void	child_external_cmd(t_shell *sh, t_cmd *cmd, char *path,
	char **argv)
{
	setpgid(0, 0);
	ms_reset_child_signals();
	if (sh->tty_fd > STDERR_FILENO)
		close(sh->tty_fd);
	if (ms_redirs_setup_child(cmd) != 0)
	{
		free(path);
		ms_shell_cleanup_child(sh);
		exit(1);
	}
	child_exec_path(sh, path, argv);
}

int	ms_exec_external_cmd(t_shell *sh, t_cmd *cmd, char **argv)
{
	pid_t	pid;
	char	*path;
	int		st;

	st = resolve_path(sh, argv, &path);
	if (st != 0)
		return (st);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	pid = fork();
	if (pid < 0)
	{
		free(path);
		ms_setup_signals();
		return (1);
	}
	if (pid == 0)
		child_external_cmd(sh, cmd, path, argv);
	setpgid(pid, pid);
	ms_jobctl_set_fg(sh, pid);
	return (wait_cmd(sh, pid, path));
}
