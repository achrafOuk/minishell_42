#include "../minishell.h"
#ifndef SYNTAX_H
# define SYNTAX_H

int	is_between(int num1, int num2, int min, int max);
int	is_syntax_error(t_token **tokens);
int	closed_quotes(char *str);
int	closed_paranthesis(char	*str);

#endif