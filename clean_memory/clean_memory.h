#ifndef CLEAN_MEMORY_H
# define CLEAN_MEMORY_H
# include <stdlib.h>
#include "../tokenizer/tokenizer.h"

void    free_tokens(t_token *tokens);
void    free_str(char *str);
void	free_2d(char **str);

#endif