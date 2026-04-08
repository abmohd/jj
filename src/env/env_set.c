/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_set.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abmoh-d <abmoh-d@student.42amman.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 12:00:00 by qabdel-r          #+#    #+#             */
/*   Updated: 2026/04/08 13:04:51 by abmoh-d          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env	*find_key(t_env *env, const char *k)
{
	while (env != NULL)
	{
		if (ms_strcmp(env->key, k) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

static int	set_existing(t_env *n, const char *value, int ovr)
{
	char	*v;

	if (ovr == 0)
		return (0);
	v = ms_strdup(value);
	if (v == NULL)
		return (1);
	free(n->value);
	n->value = v;
	n->has_value = 1;
	return (0);
}

static int	add_new(t_env **env, const char *key, const char *value)
{
	char	*kdup;
	char	*vdup;

	kdup = ms_strdup(key);
	vdup = ms_strdup(value);
	if (kdup == NULL || vdup == NULL)
	{
		free(kdup);
		free(vdup);
		return (1);
	}
	if (ms_env__new_and_add(env, kdup, vdup, 1) == NULL)
	{
		free(kdup);
		free(vdup);
		return (1);
	}
	return (0);
}

int	ms_env_set(t_env **env, const char *key, const char *value, int ovr)
{
	t_env	*n;

	if (env == NULL || key == NULL || value == NULL)
		return (1);
	n = find_key(*env, key);
	if (n != NULL)
		return (set_existing(n, value, ovr));
	return (add_new(env, key, value));
}
