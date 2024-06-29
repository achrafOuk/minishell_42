/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils3.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 15:22:56 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/29 15:31:07 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	find_exp_border(t_exanding *ex, char *exp, int is_quoted)
{
	if (exp[ex->s] && is_quoted)
	{
		ex->s++;
		ex->e = ex->s;
		while (exp[ex->e] && is_quoted != get_quote_type(exp, ex->e))
			ex->e++;
	}
	else if (exp[ex->s] && !is_quoted)
	{
		ex->e = ex->i + 1;
		while (exp[ex->e] && is_quoted == get_quote_type(exp, ex->e))
			ex->e++;
	}
}
