/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ranger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 18:22:14 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/12 14:43:14 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	re_order(t_env **env)
{
	int		swaped;
	t_env	*en;
	t_env	*tmp;

	en = *env;
	tmp = en;
	swaped = 1;
	if (!env || !*env)
		return ;
	while (swaped)
	{
		en = tmp;
		swaped = 0;
		while (en->next)
		{
			if (ft_strncmp(en->en, en->next->en) > 0)
			{
				ft_swap(&en->en, &en->next->en);
				swaped = 1;
			}
			en = en->next;
		}
	}
}
