/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 16:35:52 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/19 16:37:30 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_quote_type(char *expression, int i)
{
	int	quote_type;

	quote_type = 0;
	if (expression[i] == '\'')
		return (quote_type = 1);
	else if (expression[i] == '\"')
		return (quote_type = 2);
	return (0);
}

int	is_end_of_expression(char c)
{
	if (c == ' ')
		return (1);
	if (c == '\0')
		return (1);
	if (!ft_isdigit(c) && !ft_isalpha(c) && c != '_')
		return (1);
	return (0);
}

char	*clean_text(char *expression, t_gc **gc)
{
	char	*result;

	if (expression && expression[0] == '"')
	{
		result = ft_substr(expression, 1, ft_strlen(expression) - 1, gc);
		return (result);
	}
	return (expression);
}

int	find_end_of_expanding(char *expression, int index)
{
	int	i;

	if (!expression)
		return (0);
	i = index;
	if (expression[i] == '?' || ft_isdigit(expression[i]))
		return (i);
	while (!is_end_of_expression(expression[i]))
		i++;
	return (i - 1);
}

char	**get_expanding_result(char *exp, t_exanding val, int split, t_gc **gc)
{
	char	*split_c;

	split_c = "";
	if (split)
		split_c = "\r \t";
	val.substr = ft_substr(exp, val.s, val.i - val.s, gc);
	val.res = ft_strjoin(val.res, val.substr, gc);
	val.rest = ft_split(val.res, split_c, gc);
	return (val.rest);
}
