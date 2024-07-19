/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_ops.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:56:29 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/19 08:40:51 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	env_print(t_env **env)
{
	t_env	*en;

	if (!env || !*env)
		return (0);
	en = *env;
	while (en)
	{
		if (is_contain('=', en->en))
		{
			ft_putstr(en->en);
			ft_putstr("\n");
		}
		en = en->next;
	}
	return (0);
}

int	export_print(t_env **env, t_gc **gc)
{
	t_env		*en;
	t_val_var	pair;

	if (!env || !*env)
		return (0);
	en = *env;
	re_order(&en);
	while (en)
	{
		pair = env_pair(en->en, gc);
		if (ft_strlen(en->en))
		{
			ft_putstr("declare -x ");
			ft_putstr(pair.var);
		}
		if (is_contain('=', en->en))
		{
			ft_putstr("=\"");
			ft_putstr(pair.val);
			ft_putstr("\"");
		}
		ft_putstr("\n");
		en = en->next;
	}
	return (0);
}

t_env	*dup_env(char **env, t_gc **gc)
{
	int		i;
	t_env	*res;

	i = 0;
	res = NULL;
	if (!env || !*env)
		return (0);
	while (env[i])
	{
		lst_add_back_env(&res, create_env(env[i], gc));
		i++;
	}
	return (res);
}

void	search_and_destroy(t_env **env, char *arg)
{
	t_env	*tmp;
	t_env	*en;

	if (!env || !*env || !arg)
		return ;
	en = *env;
	if (en && envcmp(en->en, arg))
	{
		*env = en->next;
		return ;
	}
	while (en->next && !envcmp(en->next->en, arg))
		en = en->next;
	if (en->next)
	{
		tmp = en->next;
		en->next = tmp->next;
	}
}

int	unset(t_env **env, char **args)
{
	int		i;
	int		err;

	i = 0;
	err = 0;
	if (!env || ft_2dlen(args) == 0)
		return (0);
	while (args[i])
	{
		err += (!is_valid_ident_unset(args[i]));
		if (is_valid_ident_unset(args[i]))
			search_and_destroy(env, args[i]);
		else
		{
			ft_putstr("inavlid identifier ");
			ft_putstr(args[i]);
			ft_putstr("\n");
		}
		i++;
	}
	return (err > 0);
}
