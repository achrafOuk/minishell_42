#ifndef EXPANDER_H
# define EXPANDER_H
# include "../minishell.h"

t_env	*get_last_node_env(t_env **head);
t_env	*create_env(char *str);

int		env_print(t_env **env);
char	*find_env_var(t_env **env, char *to_find);
t_env	*dup_env(char **env);
int		export_func(t_env **env, char **args);
void	lst_add_back_env(t_env **head, t_env *new_node);

#endif