/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/03 17:59:27 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/25 13:02:24 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

char	*ft_substr(char *s, unsigned int start, size_t len, t_gc **gc)
{
	char	*substr;
	size_t	i;
	size_t	count;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start > s_len || len < 1)
		return (ft_strdup("", gc));
	if (start + len > s_len)
		return (ft_strdup(s + start, gc));
	substr = su_malloc(sizeof(char) * (len + 1), gc);
	if (substr == NULL)
		return (NULL);
	i = start;
	count = 0;
	while (s[i] != '\0' && count < len)
	{
		substr[count] = s[i];
		i++;
		count++;
	}
	substr[count] = '\0';
	return (substr);
}
