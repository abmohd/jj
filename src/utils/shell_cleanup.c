/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_cleanup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: qabdel-r <qabdel-r@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/08 16:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 16:00:00 by qabdel-r         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <readline/readline.h>
#include <stdlib.h>

void	ms_shell_cleanup_child(t_shell *sh)
{
	if (sh == NULL)
		return ;
	ms_env_clear(&sh->env);
	if (sh->curr_pipe != NULL)
		ms_pipeline_clear(&sh->curr_pipe);
	if (sh->curr_pids != NULL)
	{
		free(sh->curr_pids);
		sh->curr_pids = NULL;
	}
	rl_clear_history();
}
