/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:39:16 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/20 20:13:34 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

char	*join_key_val(char *key, char *value)
{
	int		keylen;
	int		vallen;
	char	*newvar;

	keylen = 0;
	vallen = 0;
	while (key[keylen])
		keylen++;
	while (value[vallen])
		vallen++;
	newvar = malloc(keylen + vallen + 2);
	if (!newvar)
		return (NULL);
	ft_strlcpy(newvar, key, keylen + 1);
	newvar[keylen] = '=';
	ft_strlcpy(newvar + keylen + 1, value, vallen + 1);
	return (newvar);
}

char	**env_array(t_env *env)
{
	char	**env_array;
	t_env	*tmp;
	int		i;

	i = 0;
	tmp = env;
	while (++i && tmp)
		tmp = tmp->next;
	env_array = (char **)malloc(sizeof(char **) * (i + 1));
	if (!env_array)
		return (perror("Alloc"), NULL);
	i = 0;
	tmp = env;
	while (tmp)
	{
		env_array[i] = join_key_val(tmp->var, tmp->value);
		if (!env_array[i])
			return (perror("Alloc"), free_array_index(env_array, i), NULL);
		tmp = tmp->next;
		i++;
	}
	env_array[i] = 0;
	return (env_array);
}

int	set_env_var(t_env **my_env, char *var, char *newval)
{
	t_env	*tmp;
	int		i;
	int		len;

	tmp = *my_env;
	if (!newval)
		return (0);
	len = ft_strlen(newval) + 1;
	while (tmp)
	{
		i = 0;
		while (tmp->var[i] && tmp->var[i] != '=')
			i++;
		if (!ft_strncmp(var, tmp->var, i))
		{
			free(tmp->value);
			tmp->value = malloc((len + 1) * sizeof(char));
			if (!tmp->value)
				return (perror("malloc"), -1);
			ft_strlcpy(tmp->value, newval, len + 1);
			return (0);
		}
		tmp = tmp->next;
	}
	return (0);
}
