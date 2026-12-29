/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awidadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:22:38 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 05:22:40 by awidadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_arg(t_cmd *cmd, char *data)
{
	char	**new_args;
	int		i;
	int		new_size;

	new_size = cmd->args_amount + 1;
	new_args = malloc(sizeof(char *) * (new_size + 1));
	if (!new_args)
		return ;
	i = 0;
	while (i < cmd->args_amount)
	{
		new_args[i] = cmd->args[i];
		i++;
	}
	new_args[cmd->args_amount] = ft_strdup(data);
	new_args[new_size] = NULL;
	if (cmd->args)
		free(cmd->args);
	cmd->args = new_args;
	cmd->args_amount = new_size;
}

void	add_red(t_cmd *cmd, int type, char *file, int quoted)
{
	t_reds	*new_red;
	t_reds	*last;

	new_red = malloc(sizeof(t_reds));
	if (!new_red)
		return ;
	new_red->file = ft_strdup(file);
	new_red->type = type;
	new_red->fd = -1;
	new_red->quoted = quoted;
	new_red->next = NULL;
	if (!cmd->reds)
		cmd->reds = new_red;
	else
	{
		last = cmd->reds;
		while (last->next)
			last = last->next;
		last->next = new_red;
	}
}

t_cmd	*handle_pipe_token(t_cmd **cmds, int *cmd_count)
{
	t_cmd	*current;

	current = init_cmd();
	cmds[(*cmd_count)++] = current;
	return (current);
}

t_token	*handle_redirection_token(t_cmd *current, t_token *tmp)
{
	if (tmp->next && tmp->next->type == WORD)
	{
		add_red(current, tmp->type, tmp->next->data, tmp->next->quoted);
		tmp = tmp->next;
	}
	return (tmp);
}

void	handle_word_token(t_cmd *current, t_token *tmp)
{
	add_arg(current, tmp->data);
	if (!current->cmd)
		current->cmd = ft_strdup(tmp->data);
}
