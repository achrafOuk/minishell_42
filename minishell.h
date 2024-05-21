
#ifndef MINISHELL_H
# define MINISHELL_H

typedef	struct s_env
{
	char			*en;
	struct s_env	*next;
}	t_env;

typedef	struct s_val_var
{
	char	*val;
	char	*var;
}	t_val_var;

# include "tokenizer/tokenizer.h"
# include "utils/minishell_utils.h"
# include "clean_memory/clean_memory.h"
# include "tree/tree.h"
# include "syntax_error/syntax_error.h"
# include "parser/parser.h"
# include "env_ops/env_ops.h"

#endif