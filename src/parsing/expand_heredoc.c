/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awidadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 21:40:07 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 21:44:31 by awidadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "minishell.h"

static int	handle_exit_status(char **result)
{
	char	*status;

	status = ft_itoa(g_exit_status);
	if (!status)
		return (-1);
	*result = ft_strjoin_free(*result, status, 1, 1);
	if (!*result)
		return (-1);
	return (0);
}

static int	handle_variable(char *line, int i, char **result, t_env *env)
{
	int		j;
	char	*var_name;
	char	*var_value;

	j = i + 1;
	while (line[j] && (ft_isalnum(line[j]) || line[j] == '_'))
		j++;
	var_name = ft_substr(line, i + 1, j - (i + 1));
	if (!var_name)
		return (-1);
	var_value = extract_env_val(env, var_name);
	free(var_name);
	if (var_value)
	{
		*result = ft_strjoin_free(*result, var_value, 1, 1);
		if (!*result)
			return (-1);
	}
	return (j);
}

static int	handle_dollar(char *line, int i, char **result, t_env *env)
{
	if (line[i + 1] == '?')
	{
		if (handle_exit_status(result) == 0)
			return (i + 2);
		else
			return (-1);
	}
	if (!ft_isalpha(line[i + 1]) && line[i + 1] != '_')
	{
		*result = ft_strjoin_char(*result, '$');
		if (*result)
			return (i + 1);
		else
			return (-1);
	}
	return (handle_variable(line, i, result, env));
}

char	*expand_heredoc_line(char *line, t_env *env)
{
	char	*result;
	int		i;
	int		ret;

	result = ft_strdup("");
	if (!result)
		return (NULL);
	i = 0;
	while (line[i])
	{
		if (line[i] == '$' && line[i + 1])
		{
			ret = handle_dollar(line, i, &result, env);
			if (ret < 0)
				return (free(result), NULL);
			i = ret;
		}
		else
		{
			result = ft_strjoin_char(result, line[i++]);
			if (!result)
				return (NULL);
		}
	}
	return (result);
}
