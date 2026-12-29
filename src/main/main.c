/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: awidadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 22:16:31 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/19 22:16:34 by awidadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "minishell.h"

void	end_process(t_minishell *prompt, t_env **env)
{
	if (*env)
		free_env(env);
	if (prompt)
		free(prompt);
	printf("exit\n");
	exit(g_exit_status);
}

int	minishell_process(char *line, t_minishell **prompt, t_env **env)
{
	t_token	*tokens;

	tokens = tokeniser(line);
	free(line);
	if (!check_quotess(tokens))
		return (free_syntax_error(tokens), 1);
	expand_tokens(tokens, *env);
	merging(tokens);
	if (!check_syntax(tokens))
		return (free_syntax_error(tokens), 1);
	*prompt = mini_build(*prompt, tokens, *env);
	free_tokens(tokens);
	sandle_heredocs(*prompt);
	if ((*prompt)->heredoc_sig)
		return (free_mini(*prompt), 1);
	if (*prompt)
		execution(*prompt, (*prompt)->cmd[0]);
	return (0);
}

int	main(int ac, char **av, char **envp)
{
	char		*line;
	t_env		*env;
	t_minishell	*prompt;

	(void)ac;
	(void)(av);
	env = copy_env(envp);
	prompt = NULL;
	line = NULL;
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	while (1)
	{
		line = readline("\033[1;32mMINISHELL> \033[0m");
		if (!line)
			end_process(prompt, &env);
		if (*line)
		{
			add_history(line);
			minishell_process(line, &prompt, &env);
		}
	}
	return (0);
}
