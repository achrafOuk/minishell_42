/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_exp2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/22 15:52:19 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/23 12:02:58 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_args_wild(char **args)
{
	int i;
	int c;

	i = 0;
	c = 0;
	if (!ft_2dlen(args))
		return (0);
	while (args[i])
	{
		if (!expand_wild_cards_counter(args[i], "."))
			c++;
		else
			c += expand_wild_cards_counter(args[i], ".");
		i++;
	}
	return (c);
}

char	**expand_cmd_wild(char **args, t_gc **gc)
{
	char	**res;
	char	**tmp;
	int		count;
	int		i;
	int		k;
	int		j;

	i = 0;
	k = 0;
	count = count_args_wild(args);
	if (!count)
		return (0);
	res = su_malloc(sizeof(char *) * (count + 1), gc);
	while (args[i])
	{
		j = 0;
		tmp = expand_wild_cards(args[i], ".", gc);
		while (tmp && tmp[j])
		{
			res[k] = ft_strdup(tmp[j], gc);
			k++;
			j++;
		}
		i++;
	}
	res[k] = 0;
	return (res);
}
