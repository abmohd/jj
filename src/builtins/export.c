/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 13:20:17 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

int			ms_is_valid_export_key(const char *s);
void		ms_print_invalid_export(const char *s);
int			ms_set_export_key_val(t_shell *sh, char *k, char *v);
int			ms_export_name_only(t_shell *sh, const char *s);

static t_env	**env_to_arr(t_env *e, int *n)
{
	t_env	**arr;
	t_env	*cur;
	int		i;

	*n = 0;
	cur = e;
	while (cur != NULL)
	{
		(*n)++;
		cur = cur->next;
	}
	if (*n == 0)
		return (NULL);
	arr = (t_env **)malloc(sizeof(t_env *) * (*n));
	if (arr == NULL)
		return (NULL);
	i = 0;
	while (i < *n)
	{
		arr[i] = e;
		e = e->next;
		i++;
	}
	return (arr);
}

static void	sort_env_arr(t_env **arr, int n)
{
	t_env	*tmp;
	int		i;
	int		j;

	i = 0;
	while (i < n - 1)
	{
		j = 0;
		while (j < n - 1 - i)
		{
			if (ms_strcmp(arr[j]->key, arr[j + 1]->key) > 0)
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	print_export_list(t_env *e)
{
	t_env	**arr;
	int		n;
	int		i;

	arr = env_to_arr(e, &n);
	if (arr == NULL)
		return ;
	sort_env_arr(arr, n);
	i = 0;
	while (i < n)
	{
		ms_putstr_fd("declare -x ", 1);
		ms_putstr_fd(arr[i]->key, 1);
		if (arr[i]->has_value == 1)
		{
			ms_putstr_fd("=\"", 1);
			ms_putstr_fd(arr[i]->value, 1);
			ms_putendl_fd("\"", 1);
		}
		else
			ms_putendl_fd("", 1);
		i++;
	}
	free(arr);
}

static int	do_one(t_shell *sh, const char *s)
{
	char	*eq;
	char	*k;
	char	*v;

	if (ms_is_valid_export_key(s) == 0)
		return (ms_print_invalid_export(s), 1);
	eq = ms_strchr(s, '=');
	if (eq == NULL)
		return (ms_export_name_only(sh, s));
	k = ms_strndup(s, (size_t)(eq - s));
	v = ms_strdup(eq + 1);
	if (k == NULL || v == NULL)
	{
		free(k);
		free(v);
		return (1);
	}
	return (ms_set_export_key_val(sh, k, v));
}

int	ms_builtin_export(t_shell *sh, char **argv)
{
	int	i;
	int	st;

	if (sh == NULL)
		return (1);
	if (argv[1] == NULL)
	{
		print_export_list(sh->env);
		return (0);
	}
	i = 1;
	st = 0;
	while (argv[i] != NULL)
	{
		if (do_one(sh, argv[i]) != 0)
			st = 1;
		i++;
	}
	return (st);
}
