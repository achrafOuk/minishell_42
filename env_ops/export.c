/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:56:35 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/20 14:18:24 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	find_and_rep_env(t_env **env, char *to_find, char *replace, t_gc **gc)
{
	t_env	*en;

	if (!env || !*env)
		return (0);
	en = *env;
	while (en && !envcmp(en->en, to_find))
		en = en->next;
	if (en && envcmp(en->en, to_find))
	{
		if (is_valid_ident(replace) == 1
			&& (!is_contain('=', en->en) + is_contain('=', replace)))
			en->en = ft_strdup(replace, gc);
		else
		{
			if (!is_contain('=', en->en))
				en->en = ft_strjoin(en->en, "=", gc);
			if (ft_strlen(get_val(replace, gc)))
				en->en = ft_strjoin(en->en,
						ft_strdup(get_val(replace, gc), gc), gc);
		}
		return (1);
	}
	else
		return (0);
}

char	*find_env_val(t_env **env, char *to_find, t_gc **gc)
{
	char	*res;
	t_env	*en;
	char	*val;

	val = NULL;
	res = NULL;
	if (!env || !*env || !to_find)
		return (res);
	en = *env;
	while (en && !envcmp(en->en, to_find))
		en = en->next;
	if (en && envcmp(en->en, to_find))
	{
		res = NULL;
		if (is_contain('=', en->en))
		{
			val = get_val(en->en, gc);
			if (!ft_strlen(val))
				res = NULL;
			else
				res = val;
		}
	}
	return (res);
}

int	export_func(t_env **env, char **args, t_gc **gc)
{
	int			i;
	int			err;

	i = -1;
	err = 0;
	if (ft_2dlen(args) == 0)
		export_print(env, gc);
	while (args && args[++i])
	{
		err += !is_valid_ident(args[i]);
		if (is_valid_ident(args[i]))
		{
			if (!find_and_rep_env(env, env_pair(args[i], gc).var, args[i], gc))
			{
				if (is_contain('+', args[i]))
					lst_add_back_env(env,
						create_env_pair(env_pair(args[i], gc), gc));
				else
					lst_add_back_env(env, create_env(args[i], gc));
			}
		}
		else
			printf("invalid identifier '%s'\n", args[i]);
	}
	return (err > 0);
}

int	env_len(t_env **exp, t_gc **gc)
{
	t_env	*env;
	int		i;
	char	*result;

	i = 0;
	if (!exp || !*exp)
		return (0);
	env = *exp;
	while (env)
	{
		result = find_env_val(exp, env->en, gc);
		if (ft_strcmp(env->en, "_") && ft_strlen(result))
			i++;
		env = env->next;
	}
	return (i);
}

char	**env_to_arr(t_env **env, t_gc **gc)
{
	char	**res;
	t_env	*exp;
	int		i;
	char	*result;

	i = 0;
	if (!env_len(env, gc))
		return (0);
	res = su_malloc(sizeof(char *) * (env_len(env, gc) + 1), gc);
	exp = *env;
	while (exp)
	{
		result = find_env_val(env, exp->en, gc);
		if (ft_strcmp(exp->en, "_") && ft_strlen(result))
			res[i++] = ft_strdup(exp->en, gc);
		exp = exp->next;
	}
	res[i] = 0;
	return (res);
}
