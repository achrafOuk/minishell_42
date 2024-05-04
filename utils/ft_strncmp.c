/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:37:18 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/04 14:52:14 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell_utils.h"

int	ft_strncmp(const char *s1, const char *s2)
{
	int	i;
	int	r;

	i = 0;
	if (!s2 || !s1)
		return (1);
	while (s1[i] || s2[i])
	{
		r = s1[i] - s2[i];
		if (r > 0)
			return (1);
		if (r < 0)
			return (-1);
		i++;
	}
	return (0);
}
