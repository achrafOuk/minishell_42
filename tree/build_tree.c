/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 18:11:59 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/20 17:15:30 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	find_logical_op_im(t_tree **tree, t_cmd **tokens, t_gc **gc)
{
	t_tree	*token;
	t_tree	*subtree;
	t_tree	*op;

	*tokens = (*tokens)->next;
	op = NULL;

	token = create_node(*tokens, gc);
	*tokens = (*tokens)->next;
	if (!*tokens)
	{
		*tree = token;
		return ;
	}
	while (*tokens)
	{
		if ((*tokens)->type == AND || (*tokens)->type == OR)
		{
			subtree = create_node(*tokens, gc);
			subtree->left = create_node((*tokens)->prev, gc);
			subtree->right = create_node((*tokens)->next, gc);		
			if (op)
			{
				op->left = subtree;
				*tree = op;
			}
			else
				*tree = subtree;
			op = subtree;
		}
		*tokens = (*tokens)->next;
	}
}

void	fill_tree(t_tree **tree, t_cmd *tokens, t_gc **gc)
{
	if (!tree || !tokens)
		return ;
	find_logical_op_im(tree, &tokens, gc);
}
