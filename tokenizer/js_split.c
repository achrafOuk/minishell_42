/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   js_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/01 15:52:51 by aerrfig           #+#    #+#             */
/*   Updated: 2024/05/04 14:59:42 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

static int	is_separator(char c, char *sep)
{
	int	i;

	i = 0;
	while (sep[i])
	{
		if (sep[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static void	*free2d(char **arr)
{
	size_t	i;

	i = 0;
	if (arr)
	{
		while (arr[i])
		{
			free(arr[i]);
			i++;
		}
		free(arr);
	}
	return (0);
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
		while (is_separator(str[i], sep) && str[i] != '\0')
		{
			i++;	
			c++;
		}
		if (!is_separator(str[i], sep) && str[i] != '\0')
			c++;
		while (!is_separator(str[i], sep) && str[i] != '\0')
			i++;
	}
	return (c);
}

static char	*get_word(const char *s, char *sep, int indx)
{
	int		i;
	int		j;
	int		count;
	char	*word;

	j = 0;
	i = indx;
	count = 0;
	while (s[i] != '\0' && !is_separator(s[i], sep))
	{
		i++;
		count++;
	}
	i = indx;
	word = malloc(count + 1);
	if (!word)
		return (NULL);
	while (s[i] != '\0' && !is_separator(s[i], sep))
	{
		word[j] = s[i];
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
		while (is_separator(str[i], sep) && str[i] != '\0')
		{
			res[j] = give_me_space(str[i]);
			if (!res[j++])
				return (free2d(res));
			i++;
		}
		if (!is_separator(str[i], sep) && str[i] != '\0')
		{
			res[j] = get_word(str, sep, i);
			if (!res[j++])
				return (free2d(res));
			i++;
		}
		while (!is_separator(str[i], sep) && str[i] != '\0')
			i++;
	}
	res[j] = 0;
	return (res);	
}
