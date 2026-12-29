/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 01:29:11 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/16 01:32:11 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"
#include "libft.h"
#include "minishell.h"

void	free_array(char **array)
{
	int	i;

	i = 0;
	if (array)
	{
		while (array[i])
		{
			free(array[i]);
			i++;
		}
		free(array);
	}
}

void	cleanup(t_minishell *shell)
{
	dup2(shell->in, 0);
	dup2(shell->out, 1);
	close(shell->in);
	close(shell->out);
	free_mini(shell);
}

void	cleanup_exit(t_minishell *shell, int status)
{
	cleanup(shell);
	if (shell->env)
		free_env(&(shell->env));
	free(shell);
	exit((unsigned char)status);
}
