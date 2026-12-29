/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:21:46 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 18:15:16 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "exec.h"

int	is_redirection(t_token_type type)
{
	return (type == IN || type == OUT || type == APPEND || type == HEREDOC);
}

int	is_word_token(t_token_type type)
{
	return (type == WORD || type == QUOTE || type == SINGLE_QUOTE);
}

int	is_seperator(char c)
{
	if (c == '|' || c == '<' || c == '>' || c == '\'' || c == '"')
	{
		return (1);
	}
	return (0);
}

t_token_type	token_type(char *str)
{
	if (*str == '>' && *(str + 1) == '>')
		return (APPEND);
	if (*str == '<' && *(str + 1) == '<')
		return (HEREDOC);
	if (*str == '<')
		return (IN);
	if (*str == '>')
		return (OUT);
	if (*str == '|')
		return (PIPE);
	if (*str == '\"')
		return (QUOTE);
	if (*str == '\'')
		return (SINGLE_QUOTE);
	return (WORD);
}

char	*extract_env_val(t_env *env, char *var)
{
	t_env	*tmp;
	int		i;
	char	*value;

	i = 0;
	value = NULL;
	tmp = env;
	while (tmp)
	{
		if (!ft_strncmp(var, tmp->var, ft_strlen(var))
			&& ft_strlen(var) == ft_strlen(tmp->var))
		{
			while (tmp->var[i] && tmp->var[i] != '=')
				i++;
			value = ft_strdup((tmp->value));
			if (!value)
				return (free_env(&env), perror("malloc"), NULL);
			break ;
		}
		tmp = tmp->next;
	}
	return (value);
}
