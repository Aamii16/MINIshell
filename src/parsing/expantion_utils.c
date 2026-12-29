/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expantion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awidadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:20:05 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 05:20:08 by awidadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	find_variable_start(char *data)
{
	int	i;

	i = 0;
	while (data[i] && data[i] != '$')
		i++;
	if (!data[i + 1] || data[i + 1] == ' ' || data[i + 1] == '\''
		||data[i + 1] == '"')
		return (-1);
	return (i + 1);
}

int	get_variable_end(char *data, int start)
{
	int	i;

	i = start;
	if (data[i] == '$' || data[i] == '?')
		i++;
	else
	{
		while (data[i] && (ft_isalnum(data[i]) || data[i] == '_'))
			i++;
	}
	return (i);
}

int	should_skip_token(t_token *curr)
{
	return (curr->prev && curr->prev->type == HEREDOC);
}

int	should_expand_token(t_token *curr)
{
	return ((curr->type == QUOTE || curr->type == WORD) && ft_strchr(curr->data,
			'$'));
}
