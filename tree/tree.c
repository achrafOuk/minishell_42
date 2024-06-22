/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 19:37:15 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/12 14:45:42 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_tree	*create_node(t_cmd *token, t_gc **gc)
{
	t_tree	*node;

	node = su_malloc(sizeof(t_tree), gc);
	node->token = token;
	node->right = NULL;
	node->left = NULL;
	return (node);
}

t_tree	*insert(t_tree *tree, t_tree *subtree, t_gc **gc)
{
	if (tree->token->type == WORD)
		return (subtree);
	return (insert(tree->right, subtree, gc));
}
