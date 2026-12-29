/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 18:10:00 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/19 18:41:27 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>

typedef enum s_token_type
{
	IN,
	OUT,
	APPEND,
	HEREDOC,
	QUOTE,
	SINGLE_QUOTE,
	PIPE,
	WORD,
}					t_token_type;

typedef struct s_expansion
{
	int				quote;
	int				index;
	int				size;
	char			*name;
	int				replace;
	char			*new_data;
	int				v_size;
	int				v_index;
}					t_expansion;

typedef struct s_token
{
	void			*data;
	struct s_token	*next;
	struct s_token	*prev;
	t_token_type	type;
	int				quoted;
	int				to_merge;
}					t_token;

typedef struct s_env
{
	struct s_env	*next;
	char			*var;
	char			*value;
	int				var_num;
	// bool			exported;
}					t_env;

typedef struct s_reds
{
	char			*file;
	int				type;
	struct s_reds	*next;
	int				fd;
	int				quoted;
}					t_reds;

typedef struct s_cmd
{
	int				args_amount;
	int				cmd_num;
	char			**args;
	char			*cmd;
	char			**operators;
	t_reds			*reds;
	int				heredoc;
	char			*cmdpath;
	struct s_cmd	*next;
}					t_cmd;

typedef struct s_minishell
{
	int				in;
	int				out;
	t_cmd			**cmd;
	int				cmd_amount;
	t_env			*env;
	char			**env_arr;
	int				heredoc_sig;
}					t_minishell;

typedef struct s_prompt
{
	int				cmd_amount;
	int				cmd_amount_av;
	t_cmd			**cmd;
	char			**args;
	t_env			env;

}					t_prompt;

// tokeniser
t_token				*new_node(char *str, int len);
int					fill_node(t_token **token, char *str, int len,
						t_token_type type);
t_token				*tokeniser(char *str);
void				set_token_properties(t_token *new, char *str, int len,
						t_token_type type);
void				add_token_to_list(t_token **token, t_token *new);

// tokeniser_utils
int					len_word(char *str);
int					len_quote(char *str, char q);
int					token_len(char *str, t_token_type type);
char				get_quote_char(t_token *tmp);

// syntax
int					check_quotess(t_token *token);
int					check_pipe_syntax(t_token *tmp);
int					check_redir_syntax(t_token *tmp);
int					check_grammar(t_token *token);
int					check_syntax(t_token *token);

// expansion
char				*handle_expansion(char *data, t_expansion *exp);
void				finalize_expansion(t_expansion *exp, t_env *env);
int					extract_variable(char *data, t_expansion *exp, t_env *env);
void				process_token_expansion(t_token *curr, t_expansion *exp,
						t_env *env);
void				expand_tokens(t_token *token, t_env *env);

// expantion_utils
int					find_variable_start(char *data);
int					get_variable_end(char *data, int start);
int					should_skip_token(t_token *curr);
int					should_expand_token(t_token *curr);

// quotes
void				remove_quotes(t_token *token);

// heredoc
void				heredoc_child(t_reds *red, t_env *env, int fd,
						t_minishell *prompt);
int					handle_heredoc(t_reds *red, t_env *env,
						t_minishell *prompt);
void				sandle_heredocs(t_minishell *prompt);
int					check_heredoc_status(int status, t_reds *red,
						t_minishell *prompt);
int					handle_heredoc_line(t_reds *red, t_env *env, int fd,
						char *line);

// expand_heredoc
char				*expand_heredoc_line(char *line, t_env *env);

// parse_utils
int					count_pipes(t_token *tokens);
void				check_dollar(t_token *token);
char				*join_data(char *s1, char *s2);
void				merge_tokens(t_token *token);
void				merging(t_token *token);

// prompt
t_cmd				*init_cmd(void);
t_cmd				**parse_commands(t_token *tokens, int *count);
t_minishell			*mini_build(t_minishell *prompt, t_token *tokens,
						t_env *env);

/* prompt_utils.c */
void				add_arg(t_cmd *cmd, char *data);
void				add_red(t_cmd *cmd, int type, char *file, int quoted);
t_token				*handle_redirection_token(t_cmd *current, t_token *tmp);
void				handle_word_token(t_cmd *current, t_token *tmp);
t_cmd				*handle_pipe_token(t_cmd **cmds, int *cmd_count);

// parse_utils2
int					is_redirection(t_token_type type);
int					is_word_token(t_token_type type);
int					is_seperator(char c);
t_token_type		token_type(char *str);
char				*extract_env_val(t_env *env, char *var);
// parse_utils3
int					count_quotes(char *str, char q);
void				print_syntax_error(char *msg, char *token);
void				set_expansion_value(t_expansion *exp, t_env *env);
int					set_expansion_name(t_expansion *exp, char *data, int start,
						int end);
char				*get_heredoc_filename(void);

// freeing
void				free_red(t_reds *red);
void				free_tokens(t_token *tokens);
void				free_reds(t_reds *reds);
void				free_cmd(t_cmd *cmd);
void				free_mini(t_minishell *mini);

// freeing2
void				free_that_array(char **array);
void				free_syntax_error(t_token *token);

// signals
void				heredoc_sigint_handler(int sig);
t_minishell			*pntr_prompt(t_minishell *my_prompt);

#endif