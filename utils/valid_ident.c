/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   valid_ident.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 18:22:19 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/19 17:30:20 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_valid_ident(char *str)
{
	int	i;

	i = 0;
	if (!ft_strlen(str))
		return (0);
	if ((str[0] >= '0' && str[0] <= '9') || str[0] == '=')
		return (0);
	while (str[i] && (str[i] != '=' && str[i] != '+'))
	{
		if (!((str[i] >= '0' && str[i] <= '9')
				|| (str[i] >= 'a' && str[i] <= 'z')
				|| (str[i] >= 'A' && str[i] <= 'Z')
				|| (str[i] == '=' || str[i] == '_')))
			return (0);
		i++;
	}
	if (str[i] == '+')
	{
		if (str[i + 1] && str[i + 1] == '=')
			return (2);
		else
			return (0);
	}
	return (1);
}

int	is_valid_ident_unset(char *str)
{
	int	i;

	i = 0;
	if (!ft_strlen(str))
		return (0);
	if (str[0] && str[0] >= '0' && str[0] <= '9')
		return (0);
	while (str[i])
	{
		if (!((str[i] >= '0' && str[i] <= '9')
				|| (str[i] >= 'a' && str[i] <= 'z')
				|| (str[i] >= 'A' && str[i] <= 'Z')
				|| str[i] == '_'))
			return (0);
		i++;
	}
	return (1);
}
