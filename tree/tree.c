/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 19:37:15 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/05 15:19:55 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_tree	*create_node(t_cmd *token, t_gc **gc)
{
	t_tree	*node;

	node = su_malloc(sizeof(t_tree), gc);
	if (node)
	{
		node->token = token;
		node->right = NULL;
		node->left = NULL;
	}
	return (node);
}

t_tree	*insert(t_tree *tree, t_cmd *token, t_gc **gc)
{
	if (tree == NULL)
	{
		return (create_node(token, gc));
	}
	if (tree->token->index < token->index)
	{
		tree->right = insert(tree->right, token, gc);
	}
	else
	{
		tree->left = insert(tree->left, token, gc);
	}
	return (tree);
}
