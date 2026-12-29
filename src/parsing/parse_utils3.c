/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awidadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:21:57 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 05:21:59 by awidadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "minishell.h"

int	count_quotes(char *str, char q)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	while (str[i])
	{
		if (str[i] == q)
			len++;
		i++;
	}
	return (len);
}

void	print_syntax_error(char *msg, char *token)
{
	ft_printf(2, msg);
	if (token)
	{
		ft_printf(2, " `");
		ft_printf(2, token);
		ft_printf(2, "'");
	}
	ft_printf(2, "\n");
}

void	set_expansion_value(t_expansion *exp, t_env *env)
{
	if (ft_strcmp(exp->name, "?") == 0)
	{
		exp->new_data = ft_itoa(g_exit_status);
		exp->replace = 0;
	}
	else if (ft_strcmp(exp->name, "$") == 0)
	{
		exp->new_data = "";
		exp->replace = 1;
	}
	else
	{
		exp->new_data = extract_env_val(env, exp->name);
		exp->replace = 0;
	}
}

int	set_expansion_name(t_expansion *exp, char *data, int start, int end)
{
	exp->size = end - start;
	exp->name = malloc(exp->size + 2);
	if (!exp->name)
		return (0);
	ft_strlcpy(exp->name, data + start, exp->size + 1);
	exp->name[exp->size] = '\0';
	return (1);
}

char	*get_heredoc_filename(void)
{
	static int	hd_count;
	char		*count_str;
	char		*filename;

	count_str = ft_itoa(hd_count++);
	if (!count_str)
		return (NULL);
	filename = ft_strjoin_free(".tmp_heredoc__", "_", 0, 0);
	if (!filename)
		return (free(count_str), NULL);
	filename = ft_strjoin_free(filename, count_str, 1, 1);
	return (filename);
}
