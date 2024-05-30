/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 16:07:45 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/29 16:41:08 by aoukouho         ###   ########.fr       */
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

typedef struct s_tree_data
{
	t_tree	**tree;
	t_gc	**gc;
}	t_tree_data;

t_tree	*create_node(t_cmd *token, t_gc **gc);
t_tree	*insert(t_tree *tree, t_cmd *token, t_gc **gc);
void	fill_tree(t_tree **tree, t_cmd *tokens, t_gc **gc);
void	find_operation(t_tree_data data, t_cmd *token, int in_pars, int type);
int	travel_tree(t_tree	*tree, t_env **env, t_gc **gc, int	status);
#endif
