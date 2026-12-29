/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:22:28 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 18:15:42 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd	*init_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->args_amount = 0;
	cmd->cmd = NULL;
	cmd->cmdpath = NULL;
	cmd->operators = NULL;
	cmd->reds = NULL;
	cmd->heredoc = 0;
	cmd->next = NULL;
	return (cmd);
}

void	fill_commands(t_token *tmp, t_cmd **cmds, int *cmd_count)
{
	t_cmd	*current;

	current = cmds[0];
	while (tmp)
	{
		if (tmp->type == PIPE)
			current = handle_pipe_token(cmds, cmd_count);
		else if (is_redirection(tmp->type))
			tmp = handle_redirection_token(current, tmp);
		else if (tmp->type == WORD)
			handle_word_token(current, tmp);
		tmp = tmp->next;
	}
}

void	link_commands(t_cmd **cmds, int cmd_count)
{
	int	i;

	i = 0;
	while (i < cmd_count - 1)
	{
		cmds[i]->next = cmds[i + 1];
		i++;
	}
	cmds[cmd_count - 1]->next = NULL;
	cmds[cmd_count] = NULL;
}

t_cmd	**parse_commands(t_token *tokens, int *count)
{
	t_cmd	**cmds;
	int		cmd_count;

	cmd_count = count_pipes(tokens) + 1;
	cmds = malloc(sizeof(t_cmd *) * (cmd_count + 1));
	if (!cmds)
		return (NULL);
	cmds[0] = init_cmd();
	cmd_count = 1;
	fill_commands(tokens, cmds, &cmd_count);
	link_commands(cmds, cmd_count);
	*count = cmd_count;
	return (cmds);
}

t_minishell	*mini_build(t_minishell *prompt, t_token *tokens, t_env *env)
{
	int	cmd_count;

	if (!prompt)
	{
		prompt = malloc(sizeof(t_minishell));
		if (!prompt)
			return (NULL);
	}
	prompt->env_arr = NULL;
	prompt->cmd = parse_commands(tokens, &cmd_count);
	if (!prompt->cmd)
	{
		free(prompt);
		return (NULL);
	}
	prompt->cmd_amount = cmd_count;
	prompt->env = env;
	return (prompt);
}
