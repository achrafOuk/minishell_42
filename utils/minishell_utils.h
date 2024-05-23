#ifndef MINSHELL_UTILS_H
# define MINSHELL_UTILS_H

# include <stdio.h>
# include <unistd.h>
# include "../minishell.h"

int			is_between(int num1, int num2, int min, int max);
char		*ft_strstr(char *str, char *to_find);
int			ft_strncmp(char *s1, char *s2);
char		*ft_strjoin(char *s1, char *s2, int freed);
int			check_double_token(char **str, int i);
char		*ft_strdup(char *s);
void		ft_putstr(char *str);
int			ft_strlen(char *s);
int  		is_contain(char c, char *str);
void		re_order(t_env **argv);
int			ft_2dlen(char **arr);
void		ft_swap(char **s1, char **s2);
int			is_valid_ident(char *str);
int			is_inside_q(char *str, int i);
t_val_var	env_pair(char *env_line);
char		*get_var(char *str);
char		*get_val(char *str);
int			is_valid_ident_unset(char *str);
int			envcmp(char *env, char *str);

#endif