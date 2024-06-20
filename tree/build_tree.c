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

void	build_pipes_subtree(t_tree **tree, t_cmd **tokens, t_gc **gc)
{
	t_tree	*subtree;
	t_tree	*op;

	op = create_node(*tokens, gc);	
        *tokens = (*tokens)->next;
	if (!*tokens)
	{
		*tree = op;
		return ;
	}
	while ((*tokens) )
	{
		if ((*tokens)->type == PIPE)
		{
			subtree = create_node(*tokens, gc);	
			subtree->left = create_node((*tokens)->prev, gc);
			if (!*tree)
			{
				*tree = subtree;
				build_pipes_subtree(&(*tree)->right, &(*tokens)->next, gc);
			}
			else
			{
				(*tree)->right = subtree;
				build_pipes_subtree(&(*tree)->right, &(*tokens)->next, gc);
			}
		}
		*tokens = (*tokens)->next;
	}
}


void	find_logical_op(t_tree **tree, t_cmd **tokens, t_gc **gc)
{
	t_tree	*token;
	t_tree	*subtree;
	t_tree	*op;

	op = create_node(*tokens, gc);	
        *tokens = (*tokens)->next;
	if (!*tokens)
	{
		*tree = op;
		return ;
	}
	while (*tokens)
	{
		if ((*tokens)->type == AND || (*tokens)->type == OR)
		{
			subtree = create_node(*tokens, gc);	
			subtree->left = op;	
			subtree->right = create_node((*tokens)->next, gc);	
			op = subtree;
			*tree = subtree;
		}
		*tokens = (*tokens)->next;
	}
}

void	fill_tree(t_tree **tree, t_cmd *tokens, t_gc **gc)
{
	if (!tree || !tokens)
		return ;
	//find_logical_op(tree, &tokens, gc);
	build_pipes_subtree(tree, &tokens, gc);

}
