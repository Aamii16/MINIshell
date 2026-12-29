/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:23:16 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 18:46:59 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "minishell.h"

t_minishell	*pntr_prompt(t_minishell *my_prompt)
{
	static t_minishell	*prompt;

	if (my_prompt)
		prompt = my_prompt;
	return (prompt);
}

void	heredoc_sigint_handler(int sig)
{
	t_minishell	*prompt;
	t_env		*env;

	(void)sig;
	prompt = pntr_prompt(NULL);
	if (prompt)
	{
		env = prompt->env;
		free_mini(prompt);
		free_env(&env);
		free(prompt);
	}
	g_exit_status = 130;
	write(1, "\n", 1);
	exit(130);
}
