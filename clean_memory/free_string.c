/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_string.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 18:01:23 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 18:01:24 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "clean_memory.h"

void	free_str(char *str)
{
	free(str);
}

void	free_2d(char **str)
{
	int	i;

	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		free(str[i]);
		i++;
	}
	free(str);
}
