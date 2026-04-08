/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 13:26:48 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ms_is_valid_export_key(const char *s)
{
	size_t	i;

	if (s == NULL || s[0] == '\0')
		return (0);
	if (!((s[0] >= 'A' && s[0] <= 'Z') || (s[0] >= 'a' && s[0] <= 'z')
			|| s[0] == '_'))
		return (0);
	i = 1;
	while (s[i] != '\0' && s[i] != '=')
	{
		if (!((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z')
				|| (s[i] >= '0' && s[i] <= '9') || s[i] == '_'))
			return (0);
		i++;
	}
	return (1);
}

void	ms_print_invalid_export(const char *s)
{
	ms_putstr_fd("minishell: export: `", 2);
	ms_putstr_fd(s, 2);
	ms_putendl_fd("': not a valid identifier", 2);
}

int	ms_set_export_key_val(t_shell *sh, char *k, char *v)
{
	if (ms_env_set(&sh->env, k, v, 1) != 0)
	{
		free(k);
		free(v);
		return (1);
	}
	free(k);
	free(v);
	return (0);
}

static t_env	*find_key_node(t_env *env, const char *key)
{
	while (env != NULL)
	{
		if (ms_strcmp(env->key, key) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

int	ms_export_name_only(t_shell *sh, const char *s)
{
	char	*k;
	char	*v;
	t_env	*n;

	n = find_key_node(sh->env, s);
	if (n != NULL)
		return (0);
	k = ms_strdup(s);
	v = ms_strdup("");
	if (k == NULL || v == NULL)
	{
		free(k);
		free(v);
		return (1);
	}
	if (ms_env__new_and_add(&sh->env, k, v, 0) == NULL)
	{
		free(k);
		free(v);
		return (1);
	}
	return (0);
}
