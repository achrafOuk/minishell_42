/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:51:36 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 18:20:47 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

char	*ft_strdup(char *s)
{
	char	*dest;
	int		size;
	int		i;

	i = 0;
	if (!s)
		return (NULL);
	size = ft_strlen(s);
	dest = (char *)malloc(size + 1);
	if (!dest)
		return (NULL);
	while (s[i])
	{
		dest[i] = s[i];
		i++;
	}
	dest[size] = '\0';
	return (dest);
}
