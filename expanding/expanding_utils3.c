/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanding_utils3.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 15:22:56 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/29 16:40:15 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_expanding_value(char *ex, t_minishell **data)
{
	if (ex && ex[0] == '?')
		ex = ft_itoa((*data)->status, &(*data)->garb);
	else if (ex && ex[0] == '0')
		ex = ft_strdup("minishell", &(*data)->garb);
	else
		ex = find_env_val(&(*data)->exp, ex, &(*data)->garb);
	return (ex);
}
