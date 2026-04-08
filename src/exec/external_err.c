/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   external_err.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 14:47:34 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <sys/wait.h>

int	ms_wait_status(int w)
{
	if (WIFEXITED(w))
		return (WEXITSTATUS(w));
	if (WIFSIGNALED(w))
		return (128 + WTERMSIG(w));
	return (1);
}

int	ms_print_not_found(const char *cmd)
{
	ms_putstr_fd("minishell: ", 2);
	ms_putstr_fd(cmd, 2);
	ms_putendl_fd(": command not found", 2);
	return (127);
}

int	ms_print_perm(const char *cmd)
{
	ms_putstr_fd("minishell: ", 2);
	ms_putstr_fd(cmd, 2);
	ms_putendl_fd(": Permission denied", 2);
	return (126);
}

static int	ms_print_path_error(const char *cmd, const char *msg, int st)
{
	ms_putstr_fd("minishell: ", 2);
	ms_putstr_fd(cmd, 2);
	ms_putstr_fd(": ", 2);
	ms_putendl_fd(msg, 2);
	return (st);
}

int	ms_handle_resolve_error(const char *cmd, int st)
{
	if (st == 126)
		return (ms_print_perm(cmd));
	if (st == 127)
		return (ms_print_not_found(cmd));
	if (st == 200)
		return (ms_print_path_error(cmd, "No such file or directory", 127));
	if (st == 201)
		return (ms_print_path_error(cmd, "Not a directory", 126));
	if (st == 202)
		return (ms_print_path_error(cmd, "Is a directory", 126));
	return (1);
}
