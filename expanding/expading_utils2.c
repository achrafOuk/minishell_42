/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expading_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 19:09:29 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/27 12:40:37 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "exanding.h"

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

int	is_expandable(char *expression, int index)
{
	char	quate;
	int		i;

	i = 0;
	quate = 0;
	while (i < index)
	{
		while (expression[i] != '\'' && expression[i] != '"' && i < index)
			i++;
		quate = expression[i++];
		while (i < index && expression[i] != quate)
			i++;
		if (expression[i] == quate)
			quate = ' ';
		i++;
	}
	//printf("expression :%c\n", expression[i]);
	// if (expression[i] != quate && quate != '\'') quate = ' ';
	return (quate != '\'');
}

char	*resplace_expading(char *exp, int isHereDoc, t_gc **gc, t_env **env)
{
	t_exanding	val;

	init_expanding_data(&val);
	while (exp && exp[val.i])
	{
		if (is_valid_expander(exp + val.i))
		{
			if (is_expandable(exp, val.i) || isHereDoc)
			{
				val.end = val.i - 1;
				val.substr = ft_substr(exp, val.start, val.end - val.start + 1, gc);
				val.result = ft_strjoin(val.result, val.substr, gc);
				val.end = find_end_of_expanding(exp, val.i + 1);
				val.expand = ft_substr(exp, val.i + 1, val.end - val.i, gc);
				val.expand = find_env_val(env, val.expand, gc);
				if (val.expand == NULL)
					val.expand = ft_strdup("", gc);
				val.result = ft_strjoin(val.result, val.expand, gc);
				val.start = val.end + 1;
				val.end = -1;
			}
		}
		val.i++;
	}
	val.substr = ft_substr(exp, val.start, val.i - val.start, gc);
	val.result = ft_strjoin(val.result, val.substr, gc);
	return (val.result);
}
