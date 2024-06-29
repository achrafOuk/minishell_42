/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 14:30:42 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/29 15:35:20 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_expanding_data(t_exanding *t_expand)
{
	t_expand->result = NULL;
	t_expand->f_res = NULL;
	t_expand->i = 0;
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
			ex.f_res = ft_strjoin(ex.f_res, ex.substr, &(*data)->garb);
			ex.e = find_end_of_expanding(exp, ex.i + 1);
			ex.expand = ft_substr(exp, ex.i + 1, ex.e - ex.i, &(*data)->garb);
			ex.expand = find_env_val(&(*data)->exp, ex.expand, &(*data)->garb);
			ex.f_res = ft_strjoin(ex.f_res, ex.expand, &(*data)->garb);
			ex.s = ex.e + 1;
			ex.e = -1;
		}
		ex.i++;
	}
	ex.result = get_expanding_result(exp, ex, split, &(*data)->garb);
	return (ex.result);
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
  char    *expression;
    int    counter;
    int    i;
    int    j;
    int    k;

    int is_quoted;
    int end;
    int start;
        char **expressions;
        char **result;
    t_exanding	ex;

    if (!exp)
        return (NULL);
    i = 0;
    j = 0;
    k = 0;
    counter = count_expressions(exp, data);
    expressions = ft_calloc(sizeof(char *), counter + 1, &(*data)->garb);
    while (exp[i])
    {
        is_quoted = get_quote_type(exp, i);
        start = i;
        end = i + 1;
	find_exp_border(&ex, exp, is_quoted);
        expression = ft_substr(exp, start,end - start, &(*data)->garb);
        result = replace_exp(expression, !is_quoted, data, is_quoted != 1);
        if (!is_quoted && ft_2dlen(result))
        {
            k = 0;
            expressions[j] = ft_strjoin(expressions[j], result[k], &(*data)->garb);
            k++;
            while (result[k])
                expressions[++j] = ft_strdup(result[k++], &(*data)->garb);
        }
        else if (is_quoted && ft_2dlen(result))
            expressions[j] = ft_strjoin(expressions[j], result[0], &(*data)->garb);
        i = end + (get_quote_type(exp, i) != 0);
    }
    return (expressions);
}
