/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:28:05 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/16 01:34:57 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include <fcntl.h>

int	doopen(char *file, int flag, int mode)
{
	int	fd;

	if (!*file || ft_strchr(file, ' ') || ft_strchr(file, '*'))
	{
		ft_printf(2, "%s: ambiguous redirect", flag);
		return (-1);
	}
	if (mode)
		fd = open(file, flag, mode);
	else
		fd = open(file, flag);
	if (fd == -1)
		return (ft_printf(2, "minishell: %s: %s\n", file, strerror(errno)), -1);
	return (fd);
}

int	redir(t_reds *reds)
{
	t_reds	*tmp;
	int		fd;

	tmp = reds;
	fd = 0;
	while (tmp)
	{
		if (tmp->type == OUT)
			fd = doopen(tmp->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		else if (tmp->type == APPEND)
			fd = doopen(tmp->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		else if (tmp->type == IN)
			fd = doopen(tmp->file, O_RDONLY, 0);
		else if (tmp->type == HEREDOC)
			fd = tmp->fd;
		if (fd == -1)
			return (1);
		if (tmp->type == OUT || tmp->type == APPEND)
			dup2(fd, 1);
		if (tmp->type == IN || tmp->type == HEREDOC)
			dup2(fd, 0);
		close(fd);
		tmp = tmp->next;
	}
	return (0);
}
