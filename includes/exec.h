/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:09:47 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/19 18:40:51 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include "minishell.h"
# include "libft.h"
# include <unistd.h>
# include <stdio.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <string.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <errno.h>
# include <signal.h>

typedef enum e_builtin
{
	ENV=1,
	EXPORT,
	UNSET,
	ECHO,
	PWD,
	CD,
	EXIT
}	t_builtin;

extern int	g_exit_status;

//builtin utils
t_env		*new_env_var(char *var);
t_env		*add_env_node(t_env	**env, char *new_var);
t_env		*copy_env(char **envp);
void		free_env(t_env **env);
char		*find_env_val(t_minishell *shell, char *var);
int			exportvariable(t_env **my_env, char *var);

//builtin utils
int			set_env_var(t_env **my_env, char *var, char *newval);
int			is_status_valid(char *status);
int			is_var_valid(char *var_name);
int			nonewline(char *s);
t_builtin	isbuiltin(char *cmd);
int			exec_builtin(t_minishell *shell, t_cmd *cmd);

//ch7aja utils
char		*join_cmd_path(char *path, char*cmd);
char		*find_cmd_path(t_minishell *shell, char *cmd);
char		**env_array(t_env *env);
char		*join_key_val(char *key, char *value);

//builtins
int			builtenv(t_env	*env, char **av);
int			builtexport(t_env **env, int ac, char **av);
int			builtunset(t_env **env, char **av);
int			builtpwd(t_minishell *shell);
int			builtecho(int ac, char **av);
int			builtcd(t_minishell *shell, t_env *env, int ac, char **av);
int			builtexit(t_minishell *shell, int ac, char **av);

//redirections
int			doopen(char *file, int flag, int mode);
int			redir(t_reds *reds);
char		*mkfilename(char *path);

//pipes utils
int			execpipe(t_minishell *shell, t_cmd *cmd);
int			exec_pipeline(t_minishell *shell, t_cmd *cmd);

//exutions utils
void		_waitch(int lastpid);
void		exec(t_minishell *shell, t_cmd *cmd, char *cmdpath);
int			exec_cmd(t_minishell *shell, t_cmd *cmd);
void		execution(t_minishell *shell, t_cmd *cmd);

//signals
void		set_signals(void);
void		ignore_signals(void);
void		sigint_handler(int sig);

/******************CLEANUP*******************/
void		free_array(char **array);
void		cleanup(t_minishell *shell);
void		cleanup_exit(t_minishell *shell, int status);

#endif
