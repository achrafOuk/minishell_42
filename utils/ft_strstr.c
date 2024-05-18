/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 16:04:29 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 16:04:43 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_strstr(char *str, char *to_find)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (!str || !to_find || !to_find[0])
		return (0);
	while (str[i])
	{
		while (str[i + j] && (str[i + j] == to_find[j]))
			j++;
		if (j == ft_strlen(to_find))
			break ;
		j = 0;
		i++;
	}
	if (j == ft_strlen(to_find))
		return ((str + i - j));
	return (0);
}
