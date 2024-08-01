/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:34:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/01 12:16:53 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <dirent.h>
# include <stdlib.h>
# include <signal.h>
# include <stdio.h>
# include <fcntl.h>
# include <termios.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>

# define STDIN 0
# define STDOUT 1
# define STDERR 2

# define BUFFER_SIZE 2

# define NOT_FOUND -1
# define IS_DIR -2
# define NO_PERMISSIONS -3
# define OK_F 1

# define TTY_ERR "TTY Error"
# define MALLOC_ERR "malloc failed"
# define HOME_ERR  "cd: HOME is not set"
# define CD_PER_ERR "cd: permission denied "
# define CD_NO_DIR_ERR  "cd: file is not a directory "
# define CD_PATH_NOT_FOUND_ERR "cd: no such file or directory "
# define DUP_FAILED_ERR "cannot dup files"
# define FORK_FAILED "fork failed: resource temporarily unavailable"
# define SYNTAX_ERR "syntax error"
# define CMD_ERROR "cannot find command:"
# define CD_NO_PATH_ERR "error retrieving current directory: \
getcwd: cannot access parent directories: No such file or directory"
# define NO_PATH ": No such file or directory"
# define IS_A_DIR ": Is a directory"
# define NO_PERM "permession denied:"

# define FIND_PIPE 0
# define FIND_LOGICAL_OP 1

# define DEF_PATH "PATH=/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:."

typedef struct s_env
{
	char			*en;
	struct s_env	*next;
}	t_env;

typedef struct s_val_var
{
	char	*val;
	char	*var;
}	t_val_var;

typedef struct s_gc
{
	void		*ptr;
	struct s_gc	*next;
}	t_gc;

// tokens
enum e_types
{
	WORD = 0,
	OUT_RID = 2,
	IN_RID = 3,
	HERE_DOC = 4,
	APPEND = 5,
	PIPE = 6,
	OR = 7,
	AND = 8,
	CLOSED_BRAC = 9,
	OPEN_BRAC = 10
};

typedef struct s_token
{
	char			*str;
	enum e_types	type;
	int				index;
	int				is_visited;
	struct s_token	*next;
	struct s_token	*prev;
}	t_token;

typedef struct s_redirection
{
	char					*file_name;
	int						token;
	struct s_redirection	*next;
	int						fd;
}	t_redirection;

typedef struct s_io_fd
{
	int	out;
	int	in;
	int	is_here_doc;
	int	is_expandable;
	int	err;
}	t_io_fd;

typedef struct s_expression
{
	char				*exp;
	int					is_wild_card;
	struct s_expression	*next;	
}	t_expression;

typedef struct s_cmd
{
	char			**str;
	t_expression	*expressions;
	int				type;
	int				index;
	int				is_visited;
	t_redirection	*redirections;
	struct s_io_fd	fd_io;
	struct s_cmd	*next;
	struct s_cmd	*prev;
}	t_cmd;

typedef struct s_tree
{
	t_cmd			*token;
	int				pipe[2];
	struct s_tree	*right;
	struct s_tree	*left;
}	t_tree;

typedef struct s_io_file
{
	int	write_file;
	int	read_file;
}	t_io_file;

typedef struct s_minishell
{
	struct termios	term;
	char			*input;
	char			*tmp_path;
	t_tree			*tree;
	t_token			*tokens;
	t_gc			*garb;
	t_env			*exp;
	t_cmd			*cmds;
	int				status;
	int				is_herdoc_opend;
	int				hd_int;
}	t_minishell;

typedef struct s_exanding
{
	char	*res;
	char	**rest;
	char	*substr;
	char	*exp;
	int		s;
	int		e;
	int		i;
	int		j;
	int		k;
	int		is_w;
	int		is_quoted;
	int		is_split;
}	t_exanding;

typedef struct s_tree_data
{
	t_tree	**tree;
	t_gc	**gc;
}	t_tree_data;

typedef struct s_num
{
	unsigned long long	num;
	int					is_flow;
}	t_num;

enum e_builtins
{
	NOT_BUILIN,
	ECHOO,
	CD,
	ENV,
	EXIT,
	PWD,
	EXPORT,
	UNSET
};

char			**js_split(char *str, char *sep, t_gc **gc);
int				count_tokens(char **str);
char			*double_this(char c, int *i, t_gc **gc);
int				check_double_token(char **str, int i);
char			**join_specials(char	**str, t_gc **gc);
int				is_contain(char c, char *str);
t_token			*get_last_node(t_token **head);
void			lst_add_back(t_token **head, t_token *new_node);
int				identify(char *str);
t_token			*create_token(char *str, int i, t_gc **gc);
t_token			*tokenize(char **str, t_gc **gc);
t_token			*get_tokens(char *prompt, t_gc **gc);

// parser
t_cmd			*get_last_node_cmd(t_cmd **head);
void			lst_add_back_cmd(t_cmd **head, t_cmd *new_node);
t_cmd			*parse_token(t_token **tokens, t_gc **gc);
t_redirection	*get_last_node_red(t_redirection **head);
t_redirection	*create_rid(t_token *token, t_gc **gc);
void			lst_add_back_red(t_redirection **head, t_redirection *new_node);
// utils
int				is_quote(char c);
int				is_between(int num1, int num2, int min, int max);
int				ft_strncmp(char *s1, char *s2);
char			*ft_strjoin(char *s1, char *s2, t_gc **gc);
int				check_double_token(char **str, int i);
char			*ft_strdup(char *s, t_gc **gc);
int				ft_strlen(char *s);
int				is_contain(char c, char *str);
char			*ft_strstr(char *str, char *to_find);
int				ft_error(char *msg);
int				is_inside_q(char *str, int i);
char			*ft_substr(char *s, unsigned int start, size_t len, t_gc **gc);
void			ft_swap(char **s1, char **s2);
void			re_order(t_env **env);
void			re_order_wilds(char **wilds);
void			ft_putstr(char *str);
int				envcmp(char *env, char *str);
char			*get_var(char *str, t_gc **gc);
char			*get_val(char *str, t_gc **gc);
t_val_var		env_pair(char *env_line, t_gc **gc);
int				is_valid_ident(char *str);
int				is_valid_ident_unset(char *str);
int				ft_isdigit(int c);
int				ft_isalpha(int c);
void			*ft_calloc(size_t count, size_t size, t_gc **gc);
int				ft_strcmp(const char *s1, const char *s2);
char			**ft_split(char *s, char *c, t_gc **gc);
char			*ft_strchr(const char *s, int c);
// gc
void			*su_malloc(int size, t_gc **gc);
void			clean_all_memory(t_gc **garb);

// tree
t_tree			*create_node(t_cmd *token, t_gc **gc);
t_tree			*build_tree(t_cmd **tokens, t_gc **gc);
t_tree			*fill_tree(t_cmd *tokens, t_gc **gc);

char			**expand_cmd(char **args, t_env **env, t_gc **gc);

// env-ops
t_env			*get_last_node_env(t_env **head);
void			lst_add_back_env(t_env **head, t_env *new_node);
t_env			*create_env(char *str, t_gc **gc);
t_env			*create_env_pair(t_val_var pair, t_gc **gc);
t_env			*dup_env(char **env, t_gc **gc);
int				env_print(t_env **env);
int				export_print(t_env **env, t_gc **gc);
int				find_and_rep_env(t_env **env, char *to_find,
					char *replace, t_gc **gc);
char			*find_env_val(t_env **env, char *to_find, t_gc **gc);
int				export_func(t_env **env, char **args, t_gc **gc);

// builtins
int				echo(char **input);
int				print_env(t_env **env);
int				pwd(t_minishell *data);
int				cd(char *path, t_minishell *data);
void			ft_exit(char **input, int status);
int				unset(t_env **env, char **args);
int				is_space(char c);

// syntax error
int				is_syntax_error(t_token **tokens);
int				closed_quotes(char *str);
int				closed_paranthesis(char	*str);

// expanding
int				is_end_of_expression(char c);
char			*get_expand_expression(char *str, int start, t_gc **gc);
int				get_quote_type(char *expression, int dollar_index);
int				is_valid_expander(char *expading);
int				ft_2dlen(char **arr);
int				find_end_of_expanding(char *expression, int start);

// execution
t_cmd			*get_cmd(t_cmd *cmd, t_env **env, t_gc **gc);
int				create_pipe(t_tree *tree, t_env **env, t_gc **gc,
					t_minishell *data);
int				execute_cmd(t_tree *tree, t_env **env, t_gc **gc,
					t_minishell *data);
int				execute_builin(int builtin, t_cmd *cmd, t_minishell *data);
int				execute_single_cmd(t_tree *tree, t_env **env, t_gc **gc,
					t_minishell *data);
int				dup_fd(int origin_fd, int dupped_fd);

// files and here_docs options
void			open_all_here_docs(t_cmd **cmds, t_gc **gc,
					t_minishell *data);
t_io_fd			open_files(t_redirection *out, t_redirection *in, int err);
char			*detect_inavlid_red(char *file_name, t_gc **gc,
					t_minishell *data);
int				check_write_perm(char *file);
int				check_read_perm(char *file, int	*err, int type);
int				create_file(char *file_name, int *err, int type);
t_io_fd			get_io_files(t_redirection **rids, t_gc **gc,
					t_minishell *data);

// execution utils
int				is_builtin(t_cmd *cmd);
char			**env_to_arr(t_env **env, t_gc **gc);

void			execute_command(t_tree *tree, int *status,
					t_minishell *data);

// signals
void			sig_handler(int status);
void			sigq_handler(int s);
int				get_command_signal(int status);

// visualization
void			draw_tree_hor(t_tree *tree);
void			show_cmds(t_cmd *cmds);

int				check_se_wild(char *wild, char *str);
int				count_char(char *wild);
int				find_wild(char *wild, char *str);
int				expand_wild_cards_counter(char *wild, char *dir);
char			**get_expanding_result(char *exp, t_exanding val,
					int split, t_gc **gc);
char			**get_exps(t_exanding ex, char *exp, int counter,
					t_minishell data);
void			find_exp_border(t_exanding *ex, char *exp, int is_quoted);
void			readline_and_execute(char *msg, t_minishell *data);
char			**replace_exp(char *exp, int split, t_minishell data,
					int expandit);
void			travel_tree(t_tree *tree, t_env **env, t_gc **gc,
					t_minishell *data);
void			catch_signals(void);
void			execute(t_minishell *data, int *status);
char			*ft_itoa(int n, t_gc **gc);
char			*get_expanding_value(char *ex, t_minishell data);
void			lst_add_back_expr(t_expression **head, t_expression *new_node);
t_expression	*expandit(char **exp, t_minishell *data, int is_split);
t_expression	*create_expr(char *str, int wild, t_gc **gc);
int				count_expressions(char *exp, t_minishell data, int is_split);
void			init_expanding_data(t_exanding *t_expand);
int				expand_wild_cards_counter(char *wild, char *dir);
char			**expand_wild_card(char *wild, char *dir, t_gc **gc);
char			**wild_cards_expand(t_expression **exps, t_gc **gc);
char			*remove_quotes(char	*str, t_gc **gc);
int				hd_open(char *del, t_minishell *data);
void			search_and_destroy(t_env **env, char *arg);
char			*get_next_line(int fd, t_gc **gc);
void			setpath(char *key, char *value, t_env **env, t_gc **gc);
size_t			ft_strlcpy(char *dst, char *src, size_t dstsize);
int				path_type(char *file);
#endif
