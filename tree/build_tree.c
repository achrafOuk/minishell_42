/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 18:11:59 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/01 19:52:24 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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

void	fill_tree_with_words(t_tree **tree, t_cmd *tokens, t_gc **gc)
{
	while (tokens)
	{
		if (tokens->type < PIPE)
		{
			*tree = insert(*tree, tokens, gc);
		}
		tokens = tokens->next;
	}
}

void	build_tree(t_tree **tree, t_cmd *tokens, int in_pars, t_gc **gc)
{
	t_tree_data	data;
	t_cmd		*token;

	data.tree = tree;
	data.gc = gc;
	find_operation(data, tokens, in_pars, 1);
	find_operation(data, tokens, in_pars, 0);
	token = find_unvisited_parantesis(tokens);
	if (tokens->type == OPEN_BRAC)
		tokens->is_visited = 1;
	while (token)
	{
		build_tree(tree, token, 1, gc);
		token = find_unvisited_parantesis(tokens);
	}
}

void	fill_tree(t_tree **tree, t_cmd *tokens, t_gc **gc)
{
	if (!tokens)
		return ;
	build_tree(tree, tokens, 0, gc);
	fill_tree_with_words(tree, tokens, gc);
}
