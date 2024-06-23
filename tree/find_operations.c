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
}
