/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ch7aja.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:29:20 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/20 20:15:32 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

char	*join_cmd_path(char *path, char *cmd)
{
	int		pathlen;
	int		cmdlen;
	char	*newpath;

	if (!path || !cmd)
		return (NULL);
	pathlen = 0;
	cmdlen = 0;
	newpath = NULL;
	while (path[pathlen])
		pathlen++;
	while (cmd[cmdlen])
		cmdlen++;
	newpath = malloc(pathlen + cmdlen + 2);
	if (!newpath)
		return (perror("malloc"), NULL);
	ft_strlcpy(newpath, path, pathlen + 1);
	newpath[pathlen] = '/';
	ft_strlcpy(newpath + pathlen + 1, cmd, cmdlen + 1);
	return (newpath);
}

int	check_path(char *path)
{
	struct stat	st;

	if (!stat(path, &st))
	{
		if (S_ISDIR(st.st_mode))
		{
			ft_printf(2, "minishell: %s: Is a directory\n", path);
			g_exit_status = 126;
			return (-1);
		}
		if (access(path, F_OK | X_OK) && !(st.st_mode & S_IXUSR))
		{
			ft_printf(2, "minishell: %s: Permission denied\n", path);
			g_exit_status = 126;
			return (-1);
		}
		return (0);
	}
	else
	{
		ft_printf(2, "minishell: %s: No such file or directory\n", path);
		g_exit_status = 127;
		return (-1);
	}
}

char	*check_dir(char *cmd, char *path)
{
	if (path)
		free(path);
	path = NULL;
	path = ft_strdup(cmd);
	if (-1 == check_path(path))
		return (free(path), NULL);
	return (path);
}

char	*find_cmd_path(t_minishell *shell, char *cmd)
{
	char	**split;
	char	*path;
	int		i;

	path = NULL;
	if (ft_strchr(cmd, '/'))
		return (check_dir(cmd, path));
	path = find_env_val(shell, "PATH");
	if (!path || !*path)
		return (check_dir(cmd, path));
	split = ft_split(path, ':');
	i = 0;
	while (*cmd && split[i])
	{
		free(path);
		path = join_cmd_path(split[i], cmd);
		if (!access(path, X_OK))
			return (free_array(split), path);
		i++;
	}
	ft_printf(2, "Command \'%s\' not found\n", cmd);
	g_exit_status = 127;
	return (free_array(split), free(path), NULL);
}
