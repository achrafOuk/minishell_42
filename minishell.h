/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:34:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/29 16:40:30 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <dirent.h>
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <stdio.h>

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

typedef struct s_gc
{
	void		*ptr;
	struct s_gc	*next;
}	t_gc;

# include "tokenizer/tokenizer.h"
# include "utils/minishell_utils.h"
# include "clean_memory/clean_memory.h"
# include "tree/tree.h"
# include "syntax_error/syntax_error.h"
# include "parser/parser.h"
# include "env_ops/env_ops.h"
# include "builtins/builtins.h"
# include "env_ops/env_ops.h"
# include "expanding/exanding.h"
# include "execution/execution.h"
#endif
