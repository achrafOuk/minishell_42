#include "../minishell.h"
#ifndef SYNTAX_H
# define SYNTAX_H

int	is_between(int num1, int num2, int min, int max);
int	is_syntax_error(t_token **tokens);
int	check_unclosed(char	*str);

#endif