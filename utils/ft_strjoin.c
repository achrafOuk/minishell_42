/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:48:47 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/21 16:48:49 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

static char	*free_string(char **s1, char **s2, int freed)
{
	if (s1 && *s1 && (freed == 1 || freed == 3))
	{
		free(*s1);
		*s1 = NULL;
	}
	if (s2 && *s2 && (freed > 1))
	{
		free(*s2);
		*s2 = NULL;
	}
	return (NULL);
}

char	*ft_strjoin(char *s1, char *s2, int freed)
{
	char	*result;
	size_t	i;
	size_t	j;
	size_t	len_s1;
	size_t	len_s2;

	if (!s1 && !s2)
		return (ft_strdup(""));
	len_s1 = ft_strlen(s1);
	len_s2 = ft_strlen(s2);
	result = malloc(len_s1 + len_s2 + 1);
	if (result == NULL)
		return (NULL);
	i = -1;
	while (++i < len_s1)
		result[i] = s1[i];
	j = 0;
	while (j < len_s2)
		result[i++] = s2[j++];
	result[i] = '\0';
	free_string(&s1, &s2, freed);
	return (result);
}
