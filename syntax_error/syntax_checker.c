/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_checker.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:57:12 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/12 14:47:00 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_token(int tok, int next, int prev)
{
	if (tok == OPEN_BRAC && prev != -1)
		return (is_between(next, 0, 6, 9) + (prev < 2));
	else if (is_between(tok, 0, 2, 3))
		return (is_between(0, next, 2, 10));
	else if (tok == HERE_DOC)
		return (is_between(next, 0, 2, 10));
	else if (tok == APPEND)
		return (is_between(next, 0, 2, 10));
	else if (tok == PIPE)
		return (is_between(next, prev, 6, 8) + (prev == -1));
	else if (tok == AND)
		return (is_between(next, prev, 6, 8) + (prev == -1));
	else if (tok == OR)
		return (is_between(next, prev, 6, 8) + (prev == -1));
	else if (tok == CLOSED_BRAC)
		return ((next == 0 || next == OPEN_BRAC)
			+ (is_between(prev, 0, 6, 10) && prev != CLOSED_BRAC));
	return (0);
}

int	is_syntax_error(t_token **tokens)
{
	t_token	*toks;
	int		errs;
	int		prev;
	int		next;

	errs = 0;
	prev = -1;
	next = -1;
	if (!*tokens || !tokens)
		return (0);
	toks = *tokens;
	if (toks->type == OPEN_BRAC)
		errs += is_between(toks->next->type, 0, 6, 9);
	while (toks->next)
	{
		if (toks->prev)
			prev = toks->prev->type;
		if (toks->next)
			next = toks->next->type;
		errs += check_token(toks->type, next, prev);
		toks = toks->next;
	}
	if (toks->type && toks->prev)
		errs += check_token(toks->type, -1, toks->prev->type);
	return (is_between(toks->type, 0, 2, 8) + errs);
}

int	closed_quotes(char *str)
{
	int		i;
	char	c;

	i = 0;
	while (str[i])
	{
		if (str[i] == 39 || str[i] == 34)
		{
			c = str[i++];
			while (str[i] != c && str[i])
				i++;
			if (str[i] != c)
				return (1);
		}
		i++;
	}
	return (0);
}

int	closed_paranthesis(char	*str)
{
	int		i;
	int		count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == '(' && !is_inside_q(str, i))
			count++;
		else if (str[i] == ')' && !is_inside_q(str, i))
			count--;
		i++;
	}
	return (count);
}
