/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokeniser.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:23:44 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 18:16:14 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "exec.h"

t_token	*new_node(char *str, int len)
{
	t_token	*new_node;

	new_node = malloc(sizeof(t_token));
	if (!new_node)
		return (perror("malloc"), NULL);
	new_node->data = malloc(len + 1);
	if (!new_node->data)
		return (perror("malloc"), NULL);
	ft_strlcpy(new_node->data, (void *)str, len);
	new_node->next = NULL;
	new_node->prev = NULL;
	new_node->quoted = 0;
	return (new_node);
}

void	set_token_properties(t_token *new, char *str, int len,
		t_token_type type)
{
	new->type = type;
	if (type == SINGLE_QUOTE || type == QUOTE)
		new->quoted = 1;
	if (str[len] && (str[len] == '\'' || str[len] == '"' || isalnum(str[len])
			|| str[len] == '$') && (type == WORD || type == QUOTE
			|| type == SINGLE_QUOTE))
		new->to_merge = 1;
	else
		new->to_merge = 0;
}

void	add_token_to_list(t_token **token, t_token *new)
{
	t_token	*tmp;

	if (!(*token))
	{
		*token = new;
		return ;
	}
	tmp = *token;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	new->prev = tmp;
}

int	fill_node(t_token **token, char *str, int len, t_token_type type)
{
	t_token	*new;

	if (!len || !str)
		return (0);
	new = new_node(str, len);
	if (!new)
		return (0);
	set_token_properties(new, str, len, type);
	add_token_to_list(token, new);
	return (1);
}

t_token	*tokeniser(char *str)
{
	t_token	*token;
	int		index;
	int		len;

	token = NULL;
	index = 0;
	index += skip_space(str);
	len = 0;
	while (str[index])
	{
		if (is_token(str[index]))
		{
			len = token_len(&str[index], token_type(str + index));
			fill_node(&token, &str[index], len, token_type(str + index));
		}
		else
		{
			len = token_len(&str[index], token_type(str + index));
			fill_node(&token, &str[index], len, token_type(str + index));
		}
		if (str[index])
			index += len + skip_space(str + index);
	}
	return (token);
}
