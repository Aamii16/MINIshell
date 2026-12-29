/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:39:13 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/20 20:21:43 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

void	free_env(t_env **env)
{
	t_env	*tmp;

	while (*env)
	{
		tmp = *env;
		*env = (*env)->next;
		free(tmp->var);
		free(tmp->value);
		free(tmp);
	}
}

t_env	*new_env_var(char *var)
{
	t_env	*new_node;
	int		len;
	int		i;

	i = 0;
	while (var[i] && var[i] != '=')
		i++;
	len = i;
	new_node = malloc(sizeof(t_env));
	new_node->var = (char *)malloc((len + 1) * sizeof(char));
	if (!(new_node->var) || !new_node)
		return (NULL);
	ft_strlcpy(new_node->var, var, len);
	len = ft_strlen(var + i + (ft_strchr(var, '=') != NULL)) \
		* (ft_strchr(var, '=') != NULL);
	new_node->value = (char *)malloc((len + 1) * sizeof(char));
	if (!(new_node->value))
		return (free(new_node->var), free(new_node), NULL);
	if (len)
		ft_strlcpy(new_node->value, var + i + 1, (len + 1));
	else
		new_node->value[0] = 0;
	new_node->next = NULL;
	return (new_node);
}

t_env	*add_env_node(t_env **env, char *new_var)
{
	t_env	*tmp;
	t_env	*new;

	if (!env)
		return (NULL);
	if (!(*env))
	{
		*env = new_env_var(new_var);
		(*env)->var_num = 0;
		return (*env);
	}
	new = new_env_var(new_var);
	tmp = *env;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	(*env)->var_num++;
	return (new);
}

t_env	*copy_env(char **envp)
{
	t_env	*my_env;
	t_env	*new;
	int		i;

	i = 0;
	my_env = NULL;
	new = NULL;
	if (!envp)
		return (NULL);
	while (envp[i])
	{
		new = add_env_node(&my_env, envp[i]);
		if (!new)
			return (printf("error adding node\n"), NULL);
		i++;
	}
	return (my_env);
}

char	*find_env_val(t_minishell *shell, char *var)
{
	t_env	*tmp;
	int		i;
	char	*value;

	i = 0;
	value = NULL;
	tmp = shell->env;
	while (tmp)
	{
		if (!ft_strncmp(var, tmp->var, ft_strlen(var)))
		{
			while (tmp->var[i] && tmp->var[i] != '=')
				i++;
			value = ft_strdup((tmp->value));
			if (!value)
				return (cleanup_exit(shell, 1), perror("malloc"), NULL);
			break ;
		}
		tmp = tmp->next;
	}
	return (value);
}
