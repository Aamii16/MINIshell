/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   freeing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awidadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:20:51 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 05:20:55 by awidadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_red(t_reds *red)
{
	if (red)
	{
		if (red->file)
			free(red->file);
		if (red->fd != -1)
			close(red->fd);
		free(red);
	}
}

void	free_tokens(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens;
		tokens = tokens->next;
		if (tmp->data)
			free(tmp->data);
		free(tmp);
	}
}

void	free_reds(t_reds *reds)
{
	t_reds	*tmp;

	while (reds)
	{
		tmp = reds;
		reds = reds->next;
		free_red(tmp);
	}
}

void	free_cmd(t_cmd *cmd)
{
	if (!cmd)
		return ;
	if (cmd->args)
		free_that_array(cmd->args);
	if (cmd->cmd)
		free(cmd->cmd);
	if (cmd->cmdpath)
		free(cmd->cmdpath);
	if (cmd->reds)
		free_reds(cmd->reds);
}

void	free_mini(t_minishell *mini)
{
	int	i;

	if (!mini)
		return ;
	i = 0;
	if (mini->cmd)
	{
		while (i < mini->cmd_amount)
		{
			if (mini->cmd[i])
			{
				free_cmd(mini->cmd[i]);
				free(mini->cmd[i]);
			}
			i++;
		}
		free(mini->cmd);
	}
	if (mini->env_arr)
		free_that_array(mini->env_arr);
}
