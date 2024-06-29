/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 16:36:24 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/29 16:38:52 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_expand_expression(char *str, int start, t_gc **gc)
{
	int end;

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
