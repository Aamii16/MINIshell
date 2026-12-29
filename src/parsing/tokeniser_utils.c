/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokeniser_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awidadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:23:57 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 05:23:59 by awidadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	len_word(char *str)
{
	int	i;

	i = 0;
	while (str[i] && !ft_isspace(str[i])
		&& !is_token(str[i]) && !is_seperator(str[i]))
		i++;
	return (i);
}

int	len_quote(char *str, char q)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == q)
			count++;
		i++;
		if (count == 2)
			break ;
	}
	return (i);
}

int	token_len(char *str, t_token_type type)
{
	if (type == WORD)
		return (len_word(str));
	if (type == APPEND || type == HEREDOC)
		return (2);
	if (type == QUOTE)
		return (len_quote(str, '"'));
	if (type == SINGLE_QUOTE)
		return (len_quote(str, '\''));
	return (1);
}

char	get_quote_char(t_token *tmp)
{
	if (tmp->type == QUOTE)
		return ('"');
	else if (tmp->type == SINGLE_QUOTE)
		return ('\'');
	return (0);
}
