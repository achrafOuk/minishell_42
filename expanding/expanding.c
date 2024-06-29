/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 14:30:42 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/29 16:34:31 by aoukouho         ###   ########.fr       */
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

char	**replace_exp(char *exp, int split, t_minishell **data, int expandit)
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
			ex.substr = ft_substr(exp, ex.s, ex.e - ex.s + 1, &(*data)->garb);
			ex.res = ft_strjoin(ex.res, ex.substr, &(*data)->garb);
			ex.e = find_end_of_expanding(exp, ex.i + 1);
			ex.expand = ft_substr(exp, ex.i + 1, ex.e - ex.i, &(*data)->garb);
			ex.expand = find_env_val(&(*data)->exp, ex.expand, &(*data)->garb);
			ex.res = ft_strjoin(ex.res, ex.expand, &(*data)->garb);
			ex.s = ex.e + 1;
			ex.e = -1;
		}
		ex.i++;
	}
	ex.rest = get_expanding_result(exp, ex, split, &(*data)->garb);
	return (ex.rest);
}

int	count_expressions(char *exp, t_minishell **data)
{
	int		is_quoted;
	int		counter;
	char	**result;
	t_exanding	ex;

	init_expanding_data(&ex);
	counter = (get_quote_type(exp, ex.i) != 0);
	while (exp[ex.i])
	{
		is_quoted = get_quote_type(exp, ex.i);
		ex.s = ex.i;
		find_exp_border(&ex, exp, is_quoted);
		ex.substr = ft_substr(exp, ex.s, ex.e - ex.s, &(*data)->garb);
		result = replace_exp(ex.substr, !is_quoted, data, (is_quoted!=1));
		if (!is_quoted && ft_2dlen(result))
			counter += ft_2dlen(result) - (ex.i != 0);
		else if (is_quoted && !counter)
			counter += 1;
		ex.i = ex.e + (get_quote_type(exp, ex.i) != 0);
    	}
    	return (counter);
}

char    **expandit(char *exp,  t_minishell **data)
{
    int    counter;
    char **expressions;
    t_exanding	ex;

    if (!exp)
        return (NULL);
    init_expanding_data(&ex);
    counter = count_expressions(exp, data);
    expressions = get_expressions(ex, exp, counter, *data);
    return (expressions);
}
