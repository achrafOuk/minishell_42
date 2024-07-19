/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 14:30:42 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/19 16:50:50 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_expanding_data(t_exanding *t_expand)
{
	t_expand->res = NULL;
	t_expand->rest = NULL;
	t_expand->i = 0;
	t_expand->is_quoted = 0;
	t_expand->j = 0;
	t_expand->k = 0;
	t_expand->s = 0;
	t_expand->e = 0;
}

char	**replace_exp(char *exp, int split, t_minishell data, int expandit)
{
	int			can_expandit;
	t_exanding	ex;

	init_expanding_data(&ex);
	while (exp[ex.i])
	{
		can_expandit = is_valid_expander(exp + ex.i);
		if (can_expandit && expandit)
		{
			ex.e = ex.i - 1;
			ex.substr = ft_substr(exp, ex.s, ex.e - ex.s + 1, &data.garb);
			ex.res = ft_strjoin(ex.res, ex.substr, &data.garb);
			ex.e = find_end_of_expanding(exp, ex.i + 1);
			ex.exp = ft_substr(exp, ex.i + 1, ex.e - ex.i, &data.garb);
			ex.exp = get_expanding_value(ex.exp, data);
			ex.res = ft_strjoin(ex.res, ex.exp, &data.garb);
			ex.s = ex.e + 1;
			ex.e = -1;
		}
		ex.i++;
	}
	ex.rest = get_expanding_result(exp, ex, split, &data.garb);
	return (ex.rest);
}

int	count_expressions(char *exp, t_minishell data, int is_split)
{
	int			is_quoted;
	int			counter;
	char		**result;
	t_exanding	ex;

	init_expanding_data(&ex);
	counter = (get_quote_type(exp, ex.i) != 0);
	while (exp[ex.i])
	{
		is_quoted = get_quote_type(exp, ex.i);
		ex.s = ex.i;
		find_exp_border(&ex, exp, is_quoted);
		ex.substr = ft_substr(exp, ex.s, ex.e - ex.s, &data.garb);
		result = replace_exp(ex.substr,
				(!is_quoted * !is_split), data, (is_quoted != 1));
		if (!is_quoted && ft_2dlen(result))
			counter += ft_2dlen(result) - (ex.i != 0);
		else if (is_quoted && !counter)
			counter += 1;
		ex.i = ex.e + (get_quote_type(exp, ex.i) != 0);
	}
	return (counter);
}

int	wild_in_q(char *str)
{
	int	i;
	int	dq;
	int	sq;

	i = 0;
	dq = 0;
	sq = 0;
	if (!str)
		return (1);
	while (str[i] && str[i] != '*')
	{
		dq += (str[i] == '\"');
		sq += (str[i] == '\'');
		i++;
	}
	return ((dq % 2 != 0) + (sq % 2 != 0));
}

t_expression	*expandit(char **exp, t_minishell *data, int is_split)
{
	int				counter;
	char			**expressions;
	int				i;
	t_exanding		ex;
	t_expression	*exprs;

	(1) && (i = -1, exprs = 0);
	if (!exp || !*exp)
		return (NULL);
	while (exp[++i])
	{
		ex.is_w = !wild_in_q(exp[i]);
		init_expanding_data(&ex);
		counter = count_expressions(exp[i], *data, is_split);
		ex.is_split = is_split;
		if (!counter)
			expressions = ft_calloc(2, sizeof(char *), &(*data).garb);
		else
			expressions = get_exps(ex, exp[i], counter, *data);
		ex.j = -1;
		while (expressions && expressions[++ex.j])
			lst_add_back_expr(&exprs, create_expr(expressions[ex.j], (ex.is_w
						* is_contain('*', expressions[ex.j])), &(*data).garb));
	}
	return (exprs);
}
