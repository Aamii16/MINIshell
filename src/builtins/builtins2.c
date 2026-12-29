/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:39:09 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/16 01:40:29 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int	builtpwd(t_minishell *shell)
{
	char	*cwd;

	cwd = find_env_val(shell, "PWD");
	if (!cwd)
		cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		return (1);
	}
	ft_printf(1, "%s\n", cwd);
	free(cwd);
	return (0);
}

int	builtecho(int ac, char **av)
{
	int	i;
	int	nonl;

	nonl = 0;
	i = 1;
	if (ac == 1)
		return (ft_printf(1, "\n"), 0);
	while (av[i] && nonewline(av[i]))
	{
		nonl = 1;
		i++;
	}
	while (i < ac)
	{
		ft_printf(1, "%s", av[i]);
		i++;
		if (i < ac)
			ft_printf(1, " ");
	}
	if (!nonl)
		ft_printf(1, "\n");
	return (0);
}

int	builtcd(t_minishell *shell, t_env *env, int ac, char **av)
{
	char	*path;

	path = getcwd(NULL, 0);
	set_env_var(&env, "OLDPWD", path);
	if (path)
		free(path);
	if (ac == 1)
	{
		path = find_env_val(shell, "HOME");
		if (!path)
			return (ft_printf(2, "cd: HOME not set\n"), 1);
		if (-1 == chdir(path))
			return (free(path), perror("chdir"), 1);
		set_env_var(&env, "PWD", path);
		return (free(path), 0);
	}
	if (ac > 2)
		return (ft_printf(2, "cd: too many arguemnts\n"), 1);
	if (chdir(av[1]) == -1)
		return (ft_printf(2, "cd: %s: ", av[1]), perror(""), 1);
	path = getcwd(NULL, 0);
	if (!path)
		return (perror(""), 1);
	set_env_var(&env, "PWD", path);
	return (free(path), 0);
}

int	builtexit(t_minishell *shell, int ac, char **av)
{
	if (ac > 2)
	{
		ft_printf(2, "minishell: exit: too many arguments\n");
		return (1);
	}
	if (ac == 2 && is_status_valid(av[1]))
		g_exit_status = (unsigned char)(ft_atoi(av[1]));
	else if (ac == 2)
	{
		ft_printf(2, "minishell: exit: %s: numeric argument required\n", av[1]);
		g_exit_status = 2;
	}
	cleanup_exit(shell, g_exit_status);
	return (g_exit_status);
}
