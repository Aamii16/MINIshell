/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:22:10 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 18:26:40 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_pipes(t_token *tokens)
{
	t_token	*tmp;
	int		count;

	count = 0;
	tmp = tokens;
	while (tmp)
	{
		if (tmp->type == PIPE)
			count++;
		tmp = tmp->next;
	}
	return (count);
}

void	check_dollar(t_token *token)
{
	char	*str;
	int		len;
	int		i;
	char	*data;

	i = 0;
	if (token->data && token->next && token->next->quoted && !token->quoted)
	{
		data = (char *)token->data;
		len = ft_strlen(data);
		if (len > 0 && data[len - 1] == '$')
		{
			str = malloc(len);
			if (!str)
				return ;
			while (data[i] && data[i] != '$')
			{
				str[i] = data[i];
				i++;
			}
			str[i] = '\0';
			free(token->data);
			token->data = (void *)str;
		}
	}
}

char	*join_data(char *s1, char *s2)
{
	size_t	len1;
	size_t	len2;
	char	*res;

	if (s1)
		len1 = strlen(s1);
	else
		len1 = 0;
	if (s2)
		len2 = strlen(s2);
	else
		len2 = 0;
	res = malloc(len1 + len2 + 1);
	if (!res)
		return (NULL);
	if (s1)
		ft_memcpy(res, s1, len1);
	if (s2)
		ft_memcpy(res + len1, s2, len2);
	res[len1 + len2] = '\0';
	return (res);
}

void	merge_tokens(t_token *token)
{
	t_token	*tmp;
	char	*merged;

	if (!token || !token->next || token->to_merge == 0)
		return ;
	token->to_merge = token->next->to_merge;
	if (token->quoted == 1 || token->next->quoted == 1)
		token->quoted = 1;
	merged = join_data(token->data, token->next->data);
	if (!merged)
		return ;
	free(token->data);
	token->data = merged;
	tmp = token->next;
	token->next = tmp->next;
	if (tmp->next)
		tmp->next->prev = token;
	free(tmp->data);
	free(tmp);
}

void	merging(t_token *token)
{
	t_token	*tmp;
	t_token	*next;

	tmp = token;
	while (tmp)
	{
		next = tmp->next;
		if (next && tmp->to_merge == 1)
		{
			check_dollar(tmp);
			merge_tokens(tmp);
		}
		else
			tmp = tmp->next;
	}
}
