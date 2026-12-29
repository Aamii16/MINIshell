/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 05:21:20 by awidadi           #+#    #+#             */
/*   Updated: 2025/08/20 22:57:15 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "minishell.h"

int	handle_heredoc_line(t_reds *red, t_env *env, int fd, char *line)
{
	char	*expanded;

	if (ft_strcmp(line, red->file) == 0)
	{
		free(line);
		return (0);
	}
	if (red->quoted == 0)
	{
		expanded = expand_heredoc_line(line, env);
		write(fd, expanded, ft_strlen(expanded));
		free(expanded);
	}
	else
		write(fd, line, ft_strlen(line));
	write(fd, "\n", 1);
	free(line);
	return (1);
}

void	heredoc_child(t_reds *red, t_env *env, int fd, t_minishell *prompt)
{
	char	*line;

	signal(SIGINT, heredoc_sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	pntr_prompt(prompt);
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			write(2, "minishell: warning: EOF\n", 24);
			break ;
		}
		if (!handle_heredoc_line(red, env, fd, line))
			break ;
	}
	free_mini(prompt);
	free_env(&env);
	free(prompt);
	close(fd);
	exit(0);
}

int	check_heredoc_status(int status, t_reds *red, t_minishell *prompt)
{
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
	{
		prompt->heredoc_sig = 1;
		g_exit_status = 130;
		return (-1);
	}
	if (red->fd < 0)
		return (-1);
	return (0);
}

int	handle_heredoc(t_reds *red, t_env *env, t_minishell *prompt)
{
	char	*filename;
	int		fd;
	pid_t	pid;
	int		status;

	filename = get_heredoc_filename();
	if (!filename)
		return (free(filename), -1);
	fd = open(filename, O_CREAT | O_RDWR | O_TRUNC, 0644);
	if (fd < 0)
		return (free(filename), -1);
	red->fd = open(filename, O_RDONLY);
	unlink(filename);
	free(filename);
	pid = fork();
	if (pid < 0)
		return (close(fd), -1);
	ignore_signals();
	if (pid == 0)
		heredoc_child(red, env, fd, prompt);
	waitpid(pid, &status, 0);
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, SIG_IGN);
	close(fd);
	return (check_heredoc_status(status, red, prompt));
}

void	sandle_heredocs(t_minishell *prompt)
{
	t_cmd	*cur_cmd;
	t_reds	*cur_red;

	prompt->heredoc_sig = 0;
	cur_cmd = prompt->cmd[0];
	while (cur_cmd && !prompt->heredoc_sig)
	{
		cur_red = cur_cmd->reds;
		while (cur_red && !prompt->heredoc_sig)
		{
			if (cur_red->type == HEREDOC)
			{
				if (handle_heredoc(cur_red, prompt->env, prompt) < 0)
					cur_cmd->heredoc = 1;
			}
			cur_red = cur_red->next;
		}
		cur_cmd = cur_cmd->next;
	}
}
