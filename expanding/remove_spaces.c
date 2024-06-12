/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_spaces.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:23:20 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/05 18:19:40 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_space(char *str)
{
	if (!ft_strncmp(str, " ") || !ft_strncmp(str, "\t"))
		return (1);
	return (0);
}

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
	while (temp[i] && (is_space(temp[i])))
		i++;
	res = ft_strjoin(res, temp[i++], gc);
	while (temp[i])
	{
		while (temp[i] && (is_space(temp[i])))
			i++;
		if (temp[i])
		{
			res = ft_strjoin(res, " ", gc);
			res = ft_strjoin(res, temp[i++], gc);
		}
	}
	return (res);
}
