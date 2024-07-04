/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ranger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 18:22:14 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/04 13:46:58 by aerrfig          ###   ########.fr       */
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

void	re_order_wilds(char **wilds)
{
	int		swaped;
	int		i;

	swaped = 1;
	if (!wilds || ft_2dlen(wilds) < 2)
		return ;
	while (swaped)
	{
		i = 0;
		swaped = 0;
		while (wilds[i + 1])
		{
			if (ft_strncmp(wilds[i], wilds[i + 1]) > 0)
			{
				ft_swap(&wilds[i], &wilds[i + 1]);
				swaped = 1;
			}
			i++;
		}
	}
}
