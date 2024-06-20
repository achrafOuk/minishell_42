/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_operations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 16:14:02 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/19 18:05:27 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	check_token_type(t_cmd *token, int is_logical_op)
{
	if (is_logical_op == FIND_LOGICAL_OP)
		return (token->type == AND || token->type == OR);
	return (token->type == PIPE);
}

void	find_operation(t_tree_data data, t_cmd *token, int in_pars, int type)
{
	int	paratesis_n;

	paratesis_n = 0;
	while (token)
	{
		paratesis_n += (token->type == CLOSED_BRAC);
		if (token->type == OPEN_BRAC)
		{
			paratesis_n--;
			if (in_pars && !paratesis_n)
				return ;
		}
		else if (!token->is_visited && check_token_type(token, type))
		{
			if ((!paratesis_n && !in_pars) || (paratesis_n == 1 && in_pars))
			{
				token->is_visited = 1;
				*data.tree = insert(*data.tree, token, data.gc);
				if (!*data.tree)
					return ;
			}
		}
		token = token->prev;
	}
}
