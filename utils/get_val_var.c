/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_val_var.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 18:30:51 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/12 14:43:14 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_var(char *str, t_gc **gc)
{
	int		i;
	char	*var;

	if (!str)
		return (0);
	i = 0;
	while (str[i] && (str[i] != '+' && str[i] != '='))
		i++;
	if (i == 0)
		return (0);
	var = su_malloc(i + 1, gc);
	if (!var)
		return (0);
	i = 0;
	while (str[i] && (str[i] != '+' && str[i] != '='))
	{
		var[i] = str[i];
		i++;
	}
	var[i] = 0;
	return (var);
}

char	*get_val(char *str, t_gc **gc)
{
	int		i;
	int		g;
	char	*val;

	if (!str)
		return (0);
	i = 0;
	g = 0;
	while (str[i] && str[i] != '=')
		i++;
	i += (str[i] == '=');
	g = ft_strlen((str + i + g));
	if (g == 0)
		return (0);
	val = su_malloc(g + 1, gc);
	if (!val)
		return (0);
	g = 0;
	while (str[i + g])
	{
		val[g] = str[i + g];
		g++;
	}
	val[g] = 0;
	return (val);
}

t_val_var	env_pair(char *env_line, t_gc **gc)
{
	t_val_var	pair;

	pair.var = get_var(env_line, gc);
	pair.val = get_val(env_line, gc);
	return (pair);
}
