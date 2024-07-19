/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 16:36:24 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/19 16:48:06 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_expand_expression(char *str, int start, t_gc **gc)
{
	int	end;

	start++;
	end = start;
	while (str[end] && !is_end_of_expression(str[end]))
		end++;
	return (ft_substr(str, start, end - start, gc));
}

int	is_valid_expander(char *expading)
{
	int	result;
	int	subresult;

	result = 0;
	if (!expading)
		return (result);
	if (expading[0] == '$')
		result = 1;
	subresult = expading[1] == '?' || expading[1] == '_';
	subresult |= ft_isdigit(expading[1]) || ft_isalpha(expading[1]);
	return (result && subresult);
}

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

char	**get_exps(t_exanding ex, char *exp, int counter, t_minishell data)
{
	char	**exps;

	exps = ft_calloc(sizeof(char *), counter + 1, &data.garb);
	exps[0] = ft_strdup("", &data.garb);
	while (exp[ex.i])
	{
		ex.is_quoted = get_quote_type(exp, ex.i);
		ex.s = ex.i;
		find_exp_border(&ex, exp, ex.is_quoted);
		ex.res = ft_substr(exp, ex.s, ex.e - ex.s, &data.garb);
		ex.rest = replace_exp(ex.res,
				(!ex.is_quoted && !ex.is_split), data, ex.is_quoted != 1);
		if (!ex.is_quoted && ft_2dlen(ex.rest))
		{
			ex.k = 0;
			exps[ex.j] = ft_strjoin(exps[ex.j], ex.rest[ex.k], &data.garb);
			ex.k++;
			while (ex.rest[ex.k])
				exps[++ex.j] = ft_strdup(ex.rest[ex.k++], &data.garb);
		}
		else if (ex.is_quoted && ft_2dlen(ex.rest))
			exps[ex.j] = ft_strjoin(exps[ex.j], ex.rest[0], &data.garb);
		ex.i = ex.e + (get_quote_type(exp, ex.i) != 0);
	}
	return (exps);
}
