/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils3.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 15:22:56 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/29 16:40:15 by aoukouho         ###   ########.fr       */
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

char	**get_expressions(t_exanding ex, char *exp, int counter, t_minishell *data)
{
	char **exps;

	exps = ft_calloc(sizeof(char *), counter + 1, &(*data).garb);
        while (exp[ex.i])
	{
		ex.is_quoted = get_quote_type(exp, ex.i);
		ex.s = ex.i;
		find_exp_border(&ex, exp, ex.is_quoted);
		ex.res = ft_substr(exp, ex.s,ex.e - ex.s, &(*data).garb);
		ex.rest = replace_exp(ex.res, !ex.is_quoted, &data, ex.is_quoted != 1);
		if (!ex.is_quoted && ft_2dlen(ex.rest))
		{
		    ex.k = 0;
		    exps[ex.j] = ft_strjoin(exps[ex.j], ex.rest[ex.k++], &(*data).garb);
		    while (ex.rest[ex.k])
			exps[++ex.j] = ft_strdup(ex.rest[ex.k++], &(*data).garb);
		}
		else if (ex.is_quoted && ft_2dlen(ex.rest))
		    exps[ex.j] = ft_strjoin(exps[ex.j], ex.rest[0], &(*data).garb);
		ex.i = ex.e + (get_quote_type(exp, ex.i) != 0);
	}
	return (exps);
}
