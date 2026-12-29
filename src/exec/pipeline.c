/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:28:55 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/20 22:57:24 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

void	exec_child(t_minishell *shell, t_cmd *cmd, int pfd[2])
{
	set_signals();
	close(pfd[0]);
	if (-1 == dup2(pfd[1], 1))
	{
		perror("dup2");
		cleanup_exit(shell, 1);
	}
	close(pfd[1]);
	if (!(cmd->cmd) && cmd->reds)
		cleanup_exit(shell, redir(cmd->reds));
	if (isbuiltin(cmd->cmd))
		cleanup_exit(shell, exec_builtin(shell, cmd));
	else
	{
		if (cmd->reds && 1 == redir(cmd->reds))
			cleanup_exit(shell, 1);
		exec(shell, cmd, cmd->cmdpath);
	}
}

int	execpipe(t_minishell *shell, t_cmd *cmd)
{
	int	pid;
	int	pfd[2];

	if (-1 == pipe(pfd))
		return (perror("pipe"), cleanup_exit(shell, 1), -1);
	if (!isbuiltin(cmd->cmd) && cmd->cmd)
		cmd->cmdpath = find_cmd_path(shell, cmd->cmd);
	pid = fork();
	if (pid == -1)
		return (perror("fork"), cleanup_exit(shell, 1), -1);
	if (pid == 0)
		exec_child(shell, cmd, pfd);
	if (pid > 0)
	{
		ignore_signals();
		close(pfd[1]);
		if (-1 == dup2(pfd[0], 0))
			return (perror("dup2"), cleanup_exit(shell, 1), -1);
		close(pfd[0]);
	}
	return (0);
}

int	exec_child_builtin(t_minishell *shell, t_cmd *cmd)
{
	int	pid;
	int	status;
	int	id;

	id = 0;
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
		status = exec_builtin(shell, cmd);
		cleanup_exit(shell, status);
	}
	else
		id = pid;
	return (id);
}

int	exec_pipeline(t_minishell *shell, t_cmd *cmd)
{
	t_cmd	*tmp;
	int		lastpid;

	tmp = cmd;
	lastpid = 0;
	while (tmp->next)
	{
		execpipe(shell, tmp);
		tmp = tmp->next;
	}
	if (isbuiltin(tmp->cmd))
		lastpid = exec_child_builtin(shell, tmp);
	else
		lastpid = exec_cmd(shell, tmp);
	dup2(shell->in, 0);
	close(shell->in);
	_waitch(lastpid);
	return (0);
}
