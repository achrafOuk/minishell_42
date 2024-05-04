
#include "clean_memory.h"

void    free_tokens(t_token *tokens)
{
    t_token *tmp;

    while (tokens)
    {
        tmp = tokens;
        tokens = tokens->next;
        free_str(tmp->str);
        free(tmp);
    }
}