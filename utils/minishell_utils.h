#ifndef MINSHELL_UTILS_H
# define MINSHELL_UTILS_H
# include <string.h>
# include <stdlib.h>

int		ft_strncmp(const char *s1, const char *s2);
char	*ft_strjoin(char *s1, char *s2);
int	check_double_token(char **str, int i);
char	*ft_strdup(char *s);
int	ft_strlen(char *s);
int  is_contain(char c, char *str);
int	ft_strcmp(const char *s1, const char *s2);
#endif