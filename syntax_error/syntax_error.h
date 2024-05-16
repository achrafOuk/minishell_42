#ifndef SYNTAX_ERROR_H
# define SYNTAX_ERROR_H
# include "../minishell.h"

int	is_syntax_error(t_token **tokens);
int	closed_quotes(char *str);
int	closed_paranthesis(char	*str);

#endif