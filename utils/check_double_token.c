/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_double_token.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:53:10 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/04 15:21:11 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

int  is_contain(char c, char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int	check_double_token(char **str, int i)
{
	return ((is_contain('<', str[i]) && is_contain('<', str[i + 1]))
		|| (is_contain('>', str[i]) && is_contain('>', str[i + 1]))
		|| (is_contain('|', str[i]) && is_contain('|', str[i + 1]))
		|| (is_contain('&', str[i]) && is_contain('&', str[i + 1])));
}
