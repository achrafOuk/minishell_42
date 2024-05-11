/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/03 18:12:14 by aerrfig           #+#    #+#             */
/*   Updated: 2024/05/11 18:51:06 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"
#include "../clean_memory/clean_memory.h"
#include "../utils/minishell_utils.h"

char	*double_this(char c, int *i)
{
	char	*res;

	res = malloc(3);
	if (!res)
		return (0);
	res[0] = c;
	res[1] = c;
	res[2] = 0;
	*i = *i + 2;
	return (res);
}

char	**join_specials(char	**str)
{
	int		i;
	int		j;
	char	**res;

	i = 0;
	j = 0;
	if (count_tokens(str) < 1)
		return (0);
	res = malloc(sizeof(char *) * (count_tokens(str) + 1));
	if (!res)
		return (free_2d(str), (char **)0);
	while (j < count_tokens(str))
	{
		if (is_contain(str[i][0], " 	"))
			i++;
		else if (check_double_token(str, i))
			res[j++] = double_this(str[i][0], &i);
		else
			res[j++] = ft_strdup(str[i++]);
	}
	res[j] = 0;
	free_2d(str);
	return (res);
}

int	count_tokens(char **str)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		count++;
		if (is_contain(str[i][0], " 	"))
		{
			count--;
			i++;
		}
		else if (check_double_token(str, i))
			i += 2;
		else
			i++;
	}
	return (count);
}
