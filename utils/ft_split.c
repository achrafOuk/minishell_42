/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 20:05:37 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/04 11:05:03 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	is_equals(char s, char *c)
{
	int	result;
	int	i;

	result = 0;
	i = 0;
	while (c[i])
	{
		if (c[i] == s)
			return (result = 1);
		i++;
	}
	return (result);
}

static size_t	ft_count_words(char *s, char *c)
{
	size_t	i;
	size_t	word_count;
	size_t	s_len;

	i = 0;
	word_count = 0;
	if (!s)
		return (0);
	s_len = ft_strlen(s);
	while (s[i] != '\0')
	{
		if (i + 1 <= s_len && !is_equals(s[i], c)
			&& (is_equals(s[i + 1], c) || s[i + 1] == '\0'))
			word_count++;
		i++;
	}
	return (word_count);
}

static char	**ft_get_words(char **s_split, char *s, char *c, t_gc **gc)
{
	size_t	start;
	size_t	end;
	size_t	i;
	size_t	j;

	start = 0;
	end = 0;
	i = 0;
	j = 0;
	while (s[i] != '\0')
	{
		if (i == 0 || (is_equals(s[i - 1], c) && !is_equals(s[i], c)))
			start = i;
		if (!is_equals(s[i], c) && (is_equals(s[i + 1], c) || s[i + 1] == '\0'))
		{
			end = i;
			s_split[j] = ft_substr(s, start, end - start + 1, gc);
			if (s_split[j] == NULL)
				return (NULL);
			j++;
		}
		i++;
	}
	s_split[j] = NULL;
	return (s_split);
}

char	**ft_split(char *s, char *c, t_gc **gc)
{
	size_t	words_count;
	char	**s_split;

	if (!s)
		return (NULL);
	words_count = ft_count_words(s, c);
	s_split = su_malloc(sizeof(char *) * (words_count + 1), gc);
	if (!s_split)
		return (NULL);
	s_split = ft_get_words(s_split, s, c, gc);
	return (s_split);
}
