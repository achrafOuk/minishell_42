/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 16:07:45 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 19:03:11 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TREE_H
# define TREE_H
# include <stdlib.h>
# include "../parser/parser.h"
# include "../utils/minishell_utils.h"

typedef struct s_tree
{
	t_cmd			*token;
	struct s_tree	*right;
	struct s_tree	*left;
}	t_tree;

t_tree	*create_node(t_cmd *token, t_gc **gc);
t_tree	*insert(t_tree *tree, t_cmd *token, t_gc **gc);
void	fill_tree(t_tree **tree, t_cmd *tokens, t_gc **gc);
void	find_operation(t_tree **tree, t_cmd *token, int in_pars, int type, t_gc **gc);
#endif
