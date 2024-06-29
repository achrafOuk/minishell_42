/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/25 15:10:32 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/25 15:11:41 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdint.h>

void	*ft_calloc(size_t count, size_t size, t_gc **gc)
{
	size_t	i;
	char	*ptr;

	if ((long) count < 0 || (long) size < 0)
		return (NULL);
	if (count != 0 && size > SIZE_MAX / count)
		return (NULL);
	i = 0;
	ptr = su_malloc(size * count, gc);
	if (ptr == NULL)
		return (NULL);
	while (i < size * count)
	{
		ptr[i] = 0;
		i++;
	}
	return (ptr);
}
