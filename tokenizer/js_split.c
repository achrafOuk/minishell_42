/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   js_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 17:14:04 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/12 14:47:00 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_separator(char *str, char *sep, int i)
{
	if (!str)
		return (0);
	return (is_contain(str[i], sep) && !is_inside_q(str, i));
}

static char	*give_me_space(char c, t_gc **gc)
{
	char	*res;

	res = su_malloc(2, gc);
	if (!res)
		return (0);
	res[0] = c;
	res[1] = '\0';
	return (res);
}

static int	count(char *str, char *sep)
{
	int	c;
	int	i;

	c = 0;
	i = 0;
	while (str[i])
	{
		while (is_separator(str, sep, i) && str[i] != '\0')
		{
			i++;
			c++;
		}
		if (!is_separator(str, sep, i) && str[i] != '\0')
			c++;
		while (!is_separator(str, sep, i) && str[i] != '\0')
			i++;
	}
	return (c);
}

static char	*get_word(char *str, char *sep, int indx, t_gc **gc)
{
	int		i;
	int		j;
	int		count;
	char	*word;

	j = 0;
	i = indx;
	count = 0;
	while (str[i] != '\0' && !is_separator(str, sep, i))
	{
		i++;
		count++;
	}
	i = indx;
	word = su_malloc(count + 1, gc);
	if (!word)
		return (NULL);
	while (str[i] != '\0' && !is_separator(str, sep, i))
	{
		word[j] = str[i];
		i++;
		j++;
	}
	word[j] = '\0';
	return (word);
}

char	**js_split(char *str, char *sep, t_gc **gc)
{
	int		i;
	int		j;
	char	**res;

	i = 0;
	j = 0;
	if (!str)
		return (0);
	res = su_malloc((count(str, sep) + 1) * sizeof(char *), gc);
	if (!res)
		return (0);
	while (str[i])
	{
		while (is_separator(str, sep, i) && str[i] != '\0')
			res[j++] = give_me_space(str[i++], gc);
		if (!is_separator(str, sep, i) && str[i] != '\0')
		{
			res[j++] = get_word(str, sep, i, gc);
			i++;
		}
		while (!is_separator(str, sep, i) && str[i] != '\0')
			i++;
	}
	res[j] = 0;
	return (res);
}
