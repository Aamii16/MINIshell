/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:19:48 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/20 22:57:41 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "minishell.h"

char	*handle_expansion(char *data, t_expansion *exp)
{
	char	*tmp;
	int		i;
	int		j;
	int		k;

	i = 0;
	j = 0;
	k = 0;
	tmp = malloc(ft_strlen(data) - exp->size + exp->v_size + 1);
	if (!tmp)
		return (NULL);
	while (data[i] && data[i] != '$')
		tmp[k++] = data[i++];
	while (exp->new_data[j])
		tmp[k++] = exp->new_data[j++];
	i += exp->size + 1;
	while (data[i])
		tmp[k++] = data[i++];
	tmp[k] = '\0';
	return (tmp);
}

void	finalize_expansion(t_expansion *exp, t_env *env)
{
	set_expansion_value(exp, env);
	if (!exp->new_data)
		exp->new_data = ft_strdup("");
	exp->v_size = ft_strlen(exp->new_data);
}

int	extract_variable(char *data, t_expansion *exp, t_env *env)
{
	int	start;
	int	end;

	start = find_variable_start(data);
	if (start == -1)
		return (0);
	end = get_variable_end(data, start);
	if (!set_expansion_name(exp, data, start, end))
		return (0);
	finalize_expansion(exp, env);
	return (1);
}

void	process_token_expansion(t_token *curr, t_expansion *exp, t_env *env)
{
	char	*new_str;
	char	*dollar;

	dollar = ft_strchr(curr->data, '$');
	while (dollar && (dollar + 1) && (ft_isalpha(*(dollar + 1))
			|| *(dollar + 1) == '_' || *(dollar + 1) == '?'
			|| *(dollar + 1) == '$'))
	{
		if (extract_variable(curr->data, exp, env))
		{
			new_str = handle_expansion(curr->data, exp);
			free(curr->data);
			curr->data = new_str;
			if (!exp->replace && exp->new_data)
				free(exp->new_data);
			free(exp->name);
		}
		dollar = ft_strchr(curr->data, '$');
	}
}

void	expand_tokens(t_token *token, t_env *env)
{
	t_token		*curr;
	t_expansion	exp;

	ft_memset(&exp, 0, sizeof(t_expansion));
	curr = token;
	while (curr)
	{
		if (should_skip_token(curr))
		{
			curr = curr->next;
			continue ;
		}
		if (should_expand_token(curr))
			process_token_expansion(curr, &exp, env);
		curr = curr->next;
	}
	remove_quotes(token);
}
