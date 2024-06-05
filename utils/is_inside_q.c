/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_inside_q.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 18:22:07 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/05 18:22:08 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_quoted_q(char *str, int i)
{
	int	w;

	w = 0;
	if (str[i] == '\'')
	{
		while (i--)
			w += (str[i] == '\"') && !check_quoted_q(str, i);
	}
	else
	{
		while (i--)
			w += (str[i] == '\'') && !check_quoted_q(str, i);
	}
	return ((w % 2 != 0) && w != 0);
}

int	is_inside_q(char *str, int i)
{
	int	dq;
	int	sq;

	dq = 0;
	sq = 0;
	if (!str)
		return (0);
	while (i--)
	{
		if (str[i] == '\"')
			dq += !check_quoted_q(str, i);
		else if (str[i] == '\'')
			sq += !check_quoted_q(str, i);
	}
	if (dq % 2 == 1 || sq % 2 == 1)
		return (1);
	return (0);
}
