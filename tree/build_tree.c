/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 18:11:59 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 16:20:41 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tree.h"

t_cmd	*find_unvisited_parantesis(t_cmd *tokens)
{
	while (tokens)
	{
		if (tokens->type == OPEN_BRAC && !tokens->is_visited)
			return (tokens);
		tokens = tokens->next;
	}
	return (NULL);
}

void	fill_tree_with_words(t_tree **tree, t_cmd *tokens)
{
	while (tokens)
	{
		if (tokens->type < PIPE)
		{
			*tree = insert(*tree, tokens);
		}
		tokens = tokens->next;
	}
}

void	build_expression_tree(t_tree **tree, t_cmd *tokens, int in_pars)
{
	t_cmd	*token;

	find_operation(tree, tokens, in_pars, 1);
	find_operation(tree, tokens, in_pars, 0);
	token = find_unvisited_parantesis(tokens);
	if (tokens->type == OPEN_BRAC)
		tokens->is_visited = 1;
	while (token)
	{
		build_expression_tree(tree, token, 1);
		token = find_unvisited_parantesis(tokens);
	}
}

void	fill_tree(t_tree **tree, t_cmd *tokens)
{
	if (!tokens)
		return ;
	build_expression_tree(tree, tokens, 0);
	fill_tree_with_words(tree, tokens);
}
