/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils3.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 15:22:56 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/03 13:44:53 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_expanding_value(char *ex, t_minishell data)
{
	if (ex && ex[0] == '?')
	{
		ex = ft_itoa(data.status, &data.garb);
		data.status = 0;
	}
	else if (ex && ex[0] == '0')
		ex = ft_strdup("minishell", &data.garb);
	else
		ex = find_env_val(&data.exp, ex, &data.garb);
	return (ex);
}
