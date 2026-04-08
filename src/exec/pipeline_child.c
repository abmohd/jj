/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 15:52:23 by abmoh-d           #+#    #+#             */
/*   Updated: 2026/04/08 15:52:25 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

void	ms_reset_child_signals(void);
void	ms_setup_child_fds(int in_fd, int out_fd);

static void	close_foreign_heredocs(t_cmd *all_cmds, t_cmd *cmd)
{
	t_redir	*r;

	while (all_cmds != NULL)
	{
		if (all_cmds != cmd)
		{
			r = all_cmds->redirs;
			while (r != NULL)
			{
				if (r->type == TOK_HEREDOC && r->hd_fd >= 0)
					close(r->hd_fd);
				r = r->next;
			}
		}
		all_cmds = all_cmds->next;
	}
}

static void	child_cleanup(t_shell *sh, t_cmd *all_cmds, char **argv, int st)
{
	if (argv != NULL)
		ms_argv_free(argv);
	ms_cmd_clear(&all_cmds);
	ms_env_clear(&sh->env);
	exit(st);
}

void	ms_child_run(t_shell *sh, t_cmd *all_cmds, t_cmd *cmd, int in_fd,
	int out_fd)
{
	char	**argv;
	int		st;

	ms_reset_child_signals();
	if (sh->tty_fd > STDERR_FILENO)
		close(sh->tty_fd);
	close_foreign_heredocs(all_cmds, cmd);
	ms_setup_child_fds(in_fd, out_fd);
	if (ms_redirs_setup_child(cmd) != 0)
		child_cleanup(sh, all_cmds, NULL, 1);
	if (cmd == NULL || cmd->args == NULL)
		child_cleanup(sh, all_cmds, NULL, 0);
	argv = ms_args_to_argv_expanded(sh, cmd->args);
	if (argv == NULL)
		child_cleanup(sh, all_cmds, NULL, 1);
	if (argv[0] == NULL || argv[0][0] == '\0')
		child_cleanup(sh, all_cmds, argv, 0);
	if (ms_is_builtin(argv[0]) == 1)
	{
		st = ms_run_builtin(sh, argv);
		child_cleanup(sh, all_cmds, argv, st);
	}
	ms_exec_external_in_child(sh, argv);
	child_cleanup(sh, all_cmds, argv, 1);
}