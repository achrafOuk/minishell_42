/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:34:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/29 16:43:15 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

typedef struct gc
{
	void		*ptr;
	struct gc	*next;
}	t_gc;

enum e_types
{
	WORD = 0,
	OUT_RID = 2,
	IN_RID = 3,
	HERE_DOC = 4,
	APPEND = 5,
	PIPE = 6,
	OR = 7,
	AND = 8,
	CLOSED_BRAC = 9,
	OPEN_BRAC = 10
};

typedef struct s_token
{
	char			*str;
	enum e_types	type;
	int				index;
	int				is_visited;
	struct s_token	*next;
	struct s_token	*prev;
}	t_token;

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
#include <unistd.h>
#include <dirent.h>
#include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <stdio.h>

#endif

