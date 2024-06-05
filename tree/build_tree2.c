/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_tree2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 15:05:15 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/05 15:19:48 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_operation(t_cmd *token, int operation)
{
	if (operation == 1)
		return (token->type == AND || token->type == OR);
	return (token->type == PIPE);
}

void	find_logical_operators(t_tree **tree, t_cmd *token, int para, t_gc **gc)
{
	int	count_parantesis;

	count_parantesis = 0;
	while (token)
	{
		count_parantesis += (token->type == OPEN_BRAC);
		if (token->type == CLOSED_BRAC)
		{
			count_parantesis--;
			if (para && !count_parantesis)
				return ;
		}
		else if (!token->is_visited && is_operation(token, 1))
		{
			if ((!count_parantesis && !para) || (count_parantesis == 1 && para))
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

void	find_pipe(t_tree **tree, t_cmd *token, int para, t_gc **gc)
{
	int	count_parantesis;

	count_parantesis = 0;
	while (token)
	{
		count_parantesis += (token->type == OPEN_BRAC);
		if (token->type == CLOSED_BRAC)
		{
			count_parantesis--;
			if (para && !count_parantesis)
				return ;
		}
		else if (!token->is_visited && is_operation(token, 0))
		{
			if ((!count_parantesis && !para) || (count_parantesis == 1 && para))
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
