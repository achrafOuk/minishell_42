/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 18:11:59 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 19:02:48 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tree.h"

void	find_logical_operators_im(t_tree **tree, t_cmd *token, int inside_paratesis, t_gc **gc)
{
	int count_parantesis;

	count_parantesis = 0;
	while (token)
	{
		if (token->type == OPEN_BRAC)
			count_parantesis++;
		else if (token->type == CLOSED_BRAC)
		{
			count_parantesis--;
			if (inside_paratesis && !count_parantesis)
				return ;
		}
		else if (!token->is_visited && (token->type == AND || token->type == OR))
		{
			if ((!count_parantesis && !inside_paratesis) || (count_parantesis == 1 && inside_paratesis))
			{
				token->is_visited = 1;
				*tree = insert(*tree, token, gc);
				if (!*tree)
					return ;
			}
		}
		token = token->next;
	}
}

void	find_pipe_im(t_tree **tree, t_cmd *token, int inside_paratesis, t_gc **gc)
{
	int	count_parantesis;

	count_parantesis = 0;
	while (token)
	{
		count_parantesis += (token->type == OPEN_BRAC);
		if (token->type == CLOSED_BRAC)
		{
			count_parantesis--;
			if (inside_paratesis && !count_parantesis)
				return ;
		}
		else if (!token->is_visited && (token->type == PIPE))
		{
			if ((!count_parantesis && !inside_paratesis) || (count_parantesis == 1 && inside_paratesis))
			{
				token->is_visited = 1;
				*tree = insert(*tree, token, gc);
				if (!*tree)
					return ;
			}
		}
		token = token->next;
	}
}

t_cmd *find_unvisited_parantesis(t_cmd *tokens)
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

void	build_expression_tree(t_tree **tree, t_cmd *tokens, int in_pars, t_gc **gc)
{
	t_cmd	*token;

	find_operation(tree, tokens, in_pars, 1, gc);
	find_operation(tree, tokens, in_pars, 0, gc);
	token = find_unvisited_parantesis(tokens);
	if (tokens->type == OPEN_BRAC)
		tokens->is_visited = 1;
	while (token)
	{
		build_expression_tree(tree, token, 1, gc);
		token = find_unvisited_parantesis(tokens);
	}
}

void	fill_tree(t_tree **tree, t_cmd *tokens, t_gc **gc)
{
	if (!tokens)
		return ;
	build_expression_tree(tree, tokens, 0, gc);
	fill_tree_with_words(tree, tokens, gc);
}
