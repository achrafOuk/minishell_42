/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   js_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 15:52:51 by aerrfig           #+#    #+#             */
/*   Updated: 2024/05/13 11:30:10 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

static int	check_quoted_q(char *str, int i)
{
	int	w;

	w = 0;
	while (i--)
		w += (str[i] == '\"');
	return (w % 2 != 0);
}

static int	is_inside_q(char *str, int i, char *sep)
{
	int	dq;
	int	sq;

	dq = 0;
	sq = 0;
	if (!str || !is_contain(str[i], sep))
		return (0);
	while (i--)
	{
		dq += (str[i] == '\"');
		if (str[i] == '\'')
			sq += !check_quoted_q(str, i);
	}
	if (dq % 2 == 1 || sq % 2 == 1)
		return (1);
	return (0);
}

int	is_separator(char *str, char *sep, int i)
{
	if (!str)
		return (0);
	return (is_contain(str[i], sep) && !is_inside_q(str, i , sep));
}

static char	*give_me_space(char c)
{
	char	*res;
	res = malloc(2);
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

static char	*get_word(char *str, char *sep, int indx)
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
	word = malloc(count + 1);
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

char	**js_split(char *str, char *sep)
{
	int		i;
	int		j;
	char	**res;

	i = 0;
	j = 0;
	if (!str)
		return (0);
	res = malloc((count(str, sep) + 1) * sizeof(char *));
	if (!res)
		return (0);
	while (str[i])
	{
		while (is_separator(str, sep, i) && str[i] != '\0')
		{
			res[j++] = give_me_space(str[i]);
			i++;
		}
		if (!is_separator(str, sep, i) && str[i] != '\0')
		{
			res[j++] = get_word(str, sep, i);
			i++;
		}
		while (!is_separator(str, sep, i) && str[i] != '\0')
			i++;
	}
	res[j] = 0;
	return (res);	
}
