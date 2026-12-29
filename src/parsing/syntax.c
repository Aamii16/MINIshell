/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:23:28 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 18:16:05 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "exec.h"

int	check_quotess(t_token *token)
{
	t_token	*tmp;
	char	*str;
	char	q;
	int		len;

	tmp = token;
	while (tmp && tmp->next)
		tmp = tmp->next;
	if (!tmp->data || (tmp->type != QUOTE && tmp->type != SINGLE_QUOTE))
		return (1);
	q = get_quote_char(tmp);
	str = tmp->data;
	len = count_quotes(str, q);
	if (len == 1)
	{
		g_exit_status = 2;
		print_syntax_error("unclosed quote", NULL);
		return (0);
	}
	return (1);
}

int	check_pipe_syntax(t_token *tmp)
{
	if (!tmp->prev || !tmp->next)
	{
		print_syntax_error("syntax error near unexpected token", "|");
		return (0);
	}
	if (tmp->next->type == PIPE)
	{
		print_syntax_error("syntax error near unexpected token", "|");
		return (0);
	}
	return (1);
}

int	check_redir_syntax(t_token *tmp)
{
	if (!tmp->next || !is_word_token(tmp->next->type))
	{
		if (!tmp->next)
			print_syntax_error("syntax error near unexpected token", "newline");
		else
			print_syntax_error("syntax error near unexpected token",
				tmp->next->data);
		return (0);
	}
	return (1);
}

int	check_grammar(t_token *token)
{
	t_token	*tmp;

	tmp = token;
	while (tmp)
	{
		if (tmp->type == PIPE && !check_pipe_syntax(tmp))
			return (0);
		else if (is_redirection(tmp->type) && !check_redir_syntax(tmp))
			return (0);
		tmp = tmp->next;
	}
	return (1);
}

int	check_syntax(t_token *token)
{
	if (!token)
		return (1);
	if (!check_grammar(token))
	{
		g_exit_status = 2;
		return (0);
	}
	return (1);
}
