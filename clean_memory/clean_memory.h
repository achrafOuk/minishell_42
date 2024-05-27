#ifndef CLEAN_MEMORY_H
# define CLEAN_MEMORY_H

# include "../minishell.h"

void	*su_malloc(int size, t_gc **gc);
void	clean_all_memory(t_gc **garb);

#endif