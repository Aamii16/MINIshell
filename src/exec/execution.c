/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:29:08 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/16 01:35:48 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int		g_exit_status = 0;

void	exec(t_minishell *shell, t_cmd *cmd, char *cmdpath)
{
	if (!cmdpath)
	{
		free_env(&(shell->env));
		cleanup_exit(shell, g_exit_status);
		exit(g_exit_status);
	}
	execve(cmdpath, cmd->args, shell->env_arr);
	cleanup_exit(shell, 1);
}

int	exec_cmd(t_minishell *shell, t_cmd *cmd)
{
	int	pid;
	int	id;

	id = 0;
	if (cmd->cmd)
		cmd->cmdpath = find_cmd_path(shell, cmd->cmd);
	pid = fork();
	ignore_signals();
	if (pid == -1)
		return (perror("fork"), cleanup_exit(shell, 1), -1);
	if (!pid)
	{
		set_signals();
		if (!(cmd->cmd) && cmd->reds)
			cleanup_exit(shell, redir(cmd->reds));
		else if (cmd->reds && 1 == redir(cmd->reds))
			cleanup_exit(shell, 1);
		exec(shell, cmd, cmd->cmdpath);
	}
	else
		id = pid;
	return (id);
}

void	_waitch(int lastpid)
{
	int	status;
	int	id;
	int	laststatus;

	status = 0;
	laststatus = 0;
	while (1)
	{
		id = wait(&status);
		if (id == -1)
			break ;
		if (lastpid == id)
			laststatus = status;
	}
	if (WIFEXITED(laststatus))
		g_exit_status = WEXITSTATUS(laststatus);
	else if (WIFSIGNALED(laststatus))
	{
		if (WTERMSIG(laststatus) == SIGINT)
			write(1, "\n", 1);
		else if (WTERMSIG(laststatus) == SIGQUIT)
			ft_printf(1, "Quit (core dumped)\n");
		g_exit_status = 128 + WTERMSIG(laststatus);
	}
}

void	execution(t_minishell *shell, t_cmd *cmd)
{
	int	id;

	shell->in = dup(0);
	shell->out = dup(1);
	id = 0;
	shell->env_arr = env_array(shell->env);
	(void)(shell);
	if (!cmd->next && !(cmd->cmd) && cmd->reds)
		g_exit_status = redir(cmd->reds);
	else if (cmd->next == NULL)
	{
		if (isbuiltin(cmd->cmd))
			g_exit_status = exec_builtin(shell, cmd);
		else
		{
			id = exec_cmd(shell, cmd);
			_waitch(id);
			signal(SIGINT, sigint_handler);
			signal(SIGQUIT, SIG_IGN);
		}
	}
	else
		exec_pipeline(shell, cmd);
	cleanup(shell);
}
