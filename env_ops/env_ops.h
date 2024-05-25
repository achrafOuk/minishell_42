#ifndef EXPANDER_H
# define EXPANDER_H
# include "../minishell.h"

# define FOUND_NO_VAL (char *)2
# define FOUND_EMPTY (char *)1
# define NOT_FOUND (char *)-1

t_env	*get_last_node_env(t_env **head);
void	lst_add_back_env(t_env **head, t_env *new_node);
t_env	*create_env(char *str, t_gc **gc);
t_env	*create_env_pair(t_val_var pair, t_gc **gc);
t_env	*dup_env(char **env, t_gc **gc);

int		env_print(t_env **env);
int		export_print(t_env **env, t_gc **gc);

int		find_and_replace_env(t_env **env, char *to_find,
			char *replace, int mode, t_gc **gc);
char	*find_env_val(t_env **env, char *to_find, t_gc **gc);
int		export_func(t_env **env, char **args, t_gc **gc);

#endif