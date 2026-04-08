/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 12:55:06 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

static int	env_arg_error(char *arg)
{
	ms_putstr_fd("minishell: env: ", 2);
	ms_putstr_fd(arg, 2);
	ms_putendl_fd(": No such file or directory", 2);
	return (127);
}

int	ms_builtin_env(t_shell *sh, char **argv)
{
	t_env	*e;

	if (sh == NULL)
		return (1);
	if (argv != NULL && argv[1] != NULL)
		return (env_arg_error(argv[1]));
	e = sh->env;
	while (e != NULL)
	{
		ms_putstr_fd(e->key, 1);
		write(1, "=", 1);
		ms_putendl_fd(e->value, 1);
		e = e->next;
	}
	return (0);
}
