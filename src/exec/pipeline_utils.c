/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/06 21:34:07 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

void	ms_reset_child_signals(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

int	ms_status_from_wait(int w)
{
	if (WIFEXITED(w))
		return (WEXITSTATUS(w));
	if (WIFSIGNALED(w))
		return (128 + WTERMSIG(w));
	return (1);
}

int	ms_wait_all(pid_t *pids, int n)
{
	int	i;
	int	w;
	int	last;

	i = 0;
	last = 0;
	while (i < n)
	{
		waitpid(pids[i], &w, 0);
		if (i == n - 1)
			last = ms_status_from_wait(w);
		i++;
	}
	return (last);
}

void	ms_setup_child_fds(int in_fd, int out_fd)
{
	if (in_fd >= 0 && in_fd != STDIN_FILENO)
	{
		dup2(in_fd, STDIN_FILENO);
		close(in_fd);
	}
	if (out_fd >= 0 && out_fd != STDOUT_FILENO)
	{
		dup2(out_fd, STDOUT_FILENO);
		close(out_fd);
	}
}
