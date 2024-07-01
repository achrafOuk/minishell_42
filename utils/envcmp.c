/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envcmp.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/01 12:37:55 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/01 12:37:57 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	envcmp(char *env, char *str)
{
	int	i;

	i = 0;
	if (!env || !str)
		return (0);
	while (env[i] && (str[i] && str[i] != '=') && str[i] == env[i])
		i++;
	if ((!env[i] || env[i] == '='))
	{
		if ((!str[i]) || str[i] == '+' || str[i] == '=')
			return (1 + (str[i] == '+'));
	}
	return (0);
}
