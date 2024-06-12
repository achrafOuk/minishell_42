/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2d_realloc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 18:21:09 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/05 18:21:11 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	strlen_2d(char **ar)
{
	int	i;

	i = 0;
	if (!ar || !ar[0])
		return (0);
	while (ar[i])
		i++;
	return (i);
}

char	**realloc_2d(char **arr, int size_add, t_gc **gc)
{
	char	**res;
	int		i;

	i = 0;
	if (!arr || !arr[0])
		return (0);
	res = su_malloc(strlen_2d(arr) + size_add + 1, gc);
	if (!res)
		return (0);
	while (arr[i])
	{
		res[i] = ft_strdup(arr[i], gc);
		i++;
	}
	while (i < strlen_2d(arr) + size_add + 1)
	{
		res[i] = 0;
		i++;
	}
	return (res);
}
