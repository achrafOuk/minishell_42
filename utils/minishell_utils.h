#ifndef MINISHELL_UTILS_H
# define MINISHELL_UTILS_H
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include "../minishell.h"

int			is_between(int num1, int num2, int min, int max);
int			ft_strncmp(char *s1, char *s2);
char		*ft_strjoin(char *s1, char *s2, t_gc **gc);
int			check_double_token(char **str, int i);
char		*ft_strdup(char *s, t_gc **gc);
int			ft_strlen(char *s);
int			is_contain(char c, char *str);
char		*ft_strstr(char *str, char *to_find);
void		ft_error(char *msg);
int			is_inside_q(char *str, int i);
char		*ft_substr(char *s, unsigned int start, size_t len, t_gc **gc);
void		ft_swap(char **s1, char **s2);
void		re_order(t_env **env);
void		ft_putstr(char *str);
int			envcmp(char *env, char *str);
char		*get_var(char *str, t_gc **gc);
char		*get_val(char *str, t_gc **gc);
t_val_var	env_pair(char *env_line, t_gc **gc);
int			is_valid_ident(char *str);
int			is_valid_ident_unset(char *str);
int			ft_isdigit(int c);
int			ft_isalpha(int c);
void		*ft_calloc(size_t count, size_t size, t_gc **gc);
int		ft_strcmp(const char *s1, const char *s2);
char		**ft_split(char  *s, char c, t_gc **gc);
#endif
