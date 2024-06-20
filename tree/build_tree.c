/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 18:11:59 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/19 18:17:57 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_cmd	*find_last_token(t_cmd	*tokens)
{
	while (tokens->next)
		tokens = tokens->next;
	return (tokens);
}

t_cmd	*find_unvisited_parantesis(t_cmd *tokens)
{
	while (tokens)
	{
		if (tokens->type == CLOSED_BRAC && !tokens->is_visited)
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
	t_cmd		*last;

	data.tree = tree;
	data.gc = gc;
	last = find_last_token(tokens);
	find_operation(data, last, in_pars, FIND_LOGICAL_OP);
	find_operation(data, last, in_pars, FIND_PIPE);
	token = find_unvisited_parantesis(tokens);
	if (tokens->type == CLOSED_BRAC)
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
