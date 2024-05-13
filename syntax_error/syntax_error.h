#include "../minishell.h"
#ifndef SYNTAX_H
# define SYNTAX_H

int	is_syntax_error(t_token **tokens);
int	closed_quotes(char *str);
int	closed_paranthesis(char	*str);

#endif