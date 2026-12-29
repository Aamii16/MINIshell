/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:38:47 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/20 21:02:41 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int	builtenv(t_env *env, char **av)
{
	t_env	*tmp;

	(void)(av);
	tmp = env;
	if (!env)
	{
		perror("env error");
		return (-1);
	}
	while (tmp)
	{
		if (tmp->value[0])
			ft_printf(1, "%s=%s\n", tmp->var, tmp->value);
		tmp = tmp->next;
	}
	return (0);
}

int	exportvariable(t_env **my_env, char *var)
{
	t_env	*tmp;
	int		len;
	int		i;

	i = 0;
	while (var[i] && var[i] != '=')
		i++;
	tmp = *my_env;
	while (tmp)
	{
		len = ft_strlen(tmp->var);
		if (!ft_strncmp(var, tmp->var, len) && i == (int)ft_strlen(var))
			return (1);
		if (!ft_strncmp(var, tmp->var, len) && i < (int)ft_strlen(var))
		{
			len = ft_strlen(var + i + 1);
			free(tmp->value);
			tmp->value = malloc((len + 1) * sizeof(char));
			ft_strlcpy(tmp->value, var + i + 1, len + 1);
			return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

int	builtexport(t_env **my_env, int ac, char **av)
{
	t_env	*tmp;
	int		notvalid;

	tmp = *my_env;
	if (ac == 1)
	{
		while (tmp)
		{
			ft_printf(1, "declare -x %s=\"%s\"\n", tmp->var, tmp->value);
			tmp = tmp->next;
		}
		return (0);
	}
	notvalid = 0;
	while (av && *(++av))
	{
		if (!is_var_valid(*av))
		{
			ft_printf(2, "export: %s not a valid identifier\n", *av);
			notvalid = 1;
		}
		else if (!exportvariable(my_env, *av))
			add_env_node(my_env, *av);
	}
	return (notvalid);
}

int	builtunset(t_env **my_env, char **var)
{
	t_env	*curr;
	t_env	*prev;
	t_env	*tmp;

	while (*(++var))
	{
		curr = *my_env;
		prev = curr;
		tmp = curr->next;
		while (curr)
		{
			if (!ft_strncmp(curr->var, *var, ft_strlen(curr->var) + 1))
			{
				tmp = curr->next;
				free(curr->var);
				free(curr->value);
				free(curr);
				prev->next = tmp;
				break ;
			}
			prev = curr;
			curr = curr->next;
		}
	}
	return (0);
}
