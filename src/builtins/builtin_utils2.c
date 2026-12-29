/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:38:52 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/18 22:20:10 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int	is_status_valid(char *status)
{
	if (ft_strchr(status, '+') || ft_strchr(status, '-'))
		status++;
	while (*status)
	{
		if (!ft_isdigit(*status))
			return (0);
		status++;
	}
	return (1);
}

int	is_var_valid(char *var_name)
{
	int	i;

	if (!var_name || !var_name[0])
		return (0);
	if (!((var_name[0] >= 'A' && var_name[0] <= 'Z')
			|| (var_name[0] >= 'a' && var_name[0] <= 'z')
			|| var_name[0] == '_'))
		return (0);
	i = 1;
	while (var_name[i] && var_name[i] != '=')
	{
		if (!((var_name[i] >= 'A' && var_name[i] <= 'Z')
				|| (var_name[i] >= 'a' && var_name[i] <= 'z')
				|| (var_name[i] >= '0' && var_name[i] <= '9')
				|| var_name[i] == '_'))
			return (0);
		i++;
	}
	return (1);
}

int	nonewline(char *s)
{
	int	i;

	i = 0;
	if (s[i] != '-')
		return (0);
	i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

t_builtin	isbuiltin(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strcmp(cmd, "env"))
		return (ENV);
	if (!ft_strcmp(cmd, "export"))
		return (EXPORT);
	if (!ft_strcmp(cmd, "unset"))
		return (UNSET);
	if (!ft_strcmp(cmd, "echo"))
		return (ECHO);
	if (!ft_strcmp(cmd, "pwd"))
		return (PWD);
	if (!ft_strcmp(cmd, "cd"))
		return (CD);
	if (!ft_strcmp(cmd, "exit"))
		return (EXIT);
	return (0);
}

int	exec_builtin(t_minishell *shell, t_cmd *cmd)
{
	if (cmd->reds)
	{
		if (1 == redir(cmd->reds))
			return (1);
	}
	if (isbuiltin(cmd->cmd) == ENV)
		return (builtenv(shell->env, cmd->args));
	if (isbuiltin(cmd->cmd) == EXPORT)
		return (builtexport(&shell->env, cmd->args_amount, cmd->args));
	if (isbuiltin(cmd->cmd) == UNSET)
		return (builtunset(&shell->env, cmd->args));
	if (isbuiltin(cmd->cmd) == ECHO)
		return (builtecho(cmd->args_amount, cmd->args));
	if (isbuiltin(cmd->cmd) == PWD)
		return (builtpwd(shell));
	if (isbuiltin(cmd->cmd) == CD)
		return (builtcd(shell, shell->env, cmd->args_amount, cmd->args));
	if (isbuiltin(cmd->cmd) == EXIT)
		return (builtexit(shell, cmd->args_amount, cmd->args));
	return (0);
}
