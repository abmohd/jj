/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 15:51:42 by abmoh-d           #+#    #+#             */
/*   Updated: 2026/04/08 15:51:52 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

int				ms_wait_all(pid_t *pids, int n);
int				ms_run_one_pipe(t_shell *sh, t_cmd *all_cmds, t_cmd *cmd,
					int fds[5], pid_t *d[2]);

static pid_t	*init_pipe(t_pipeline *p, pid_t *pgid, int *prev)
{
	pid_t	*pids;

	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	pids = (pid_t *)malloc(sizeof(pid_t) * p->count);
	*pgid = -1;
	*prev = STDIN_FILENO;
	return (pids);
}

static int	run_loop(t_shell *sh, t_pipeline *p, int fds[5], pid_t *d[2])
{
	t_cmd	*cmd;

	cmd = p->cmds;
	fds[2] = -1;
	while (++fds[2] < p->count && cmd != NULL)
	{
		if (ms_run_one_pipe(sh, p->cmds, cmd, fds, d) != 0)
			return (1);
		cmd = cmd->next;
	}
	return (0);
}

static int	cleanup_pipe(t_shell *sh, pid_t *pids, int count)
{
	int	st;

	st = ms_wait_all(pids, count);
	free(pids);
	ms_jobctl_set_fg(sh, sh->pgid);
	ms_setup_signals();
	return (st);
}

static int	pipe_fail(pid_t *pids)
{
	free(pids);
	ms_setup_signals();
	return (1);
}

int	ms_exec_pipeline(t_shell *sh, t_pipeline *p)
{
	pid_t	*pids;
	pid_t	pgid;
	int		fds[5];
	pid_t	*d[2];
	int		st;

	pids = init_pipe(p, &pgid, &fds[1]);
	if (pids == NULL)
		return (ms_setup_signals(), 1);
	sh->curr_pids = pids;
	fds[3] = p->count;
	d[0] = &pgid;
	d[1] = pids;
	st = run_loop(sh, p, fds, d);
	if (st != 0)
	{
		sh->curr_pids = NULL;
		return (pipe_fail(pids));
	}
	if (fds[1] >= 0 && fds[1] != STDIN_FILENO)
		close(fds[1]);
	if (pgid != -1)
		ms_jobctl_set_fg(sh, pgid);
	st = cleanup_pipe(sh, pids, p->count);
	sh->curr_pids = NULL;
	return (st);
}
