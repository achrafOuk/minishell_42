/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_spaces.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:23:20 by aerrfig           #+#    #+#             */
/*   Updated: 2024/05/29 14:24:55 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*remove_spaces(char *str, t_gc **gc)
{
	char	**temp;
	char	*res;
	int		i;

	i = 0;
	res = NULL;
	if (!str)
		return (0);
	temp = js_split(str, " 	", gc);
	if (!temp || !*temp)
		return (0);
	while (temp[i] && (!ft_strncmp(temp[i], " ") || !ft_strncmp(temp[i], "\t")))
		i++;
	res = ft_strjoin(res, temp[i++], gc);
	while (temp[i])
	{
		while (temp[i] && (!ft_strncmp(temp[i], " ") || !ft_strncmp(temp[i], "	")))
			i++;
		if (temp[i])
		{
			res = ft_strjoin(res, " ", gc);
			res = ft_strjoin(res, temp[i++], gc);
		}
	}
	return (res);
}
