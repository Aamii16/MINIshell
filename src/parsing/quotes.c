/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:23:01 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 18:15:49 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	process_quoted_token(t_token *curr)
{
	char	*new_str;
	char	*str;
	int		i;
	int		j;
	int		len;

	i = 0;
	j = 0;
	str = (char *)curr->data;
	len = ft_strlen(str);
	new_str = malloc(len - 1);
	ft_memcpy(new_str, str + 1, len - 2);
	new_str[len - 2] = '\0';
	free(curr->data);
	curr->data = new_str;
	curr->type = WORD;
}

void	remove_quotes(t_token *token)
{
	t_token	*curr;

	curr = token;
	while (curr)
	{
		if (curr->type == QUOTE || curr->type == SINGLE_QUOTE)
			process_quoted_token(curr);
		curr = curr->next;
	}
}
