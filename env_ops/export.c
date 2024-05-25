#include "env_ops.h"

int	find_and_replace_env(t_env **env, char *to_find, char *replace, int mode, t_gc **gc)
{
	t_env	*en;

	if (!env || !*env)
		return (0);
	en = *env;
	while (en && !envcmp(en->en, to_find))
		en = en->next;
	if (en && envcmp(en->en, to_find))
	{
		if (mode == 1 && (!is_contain('=', en->en) + is_contain('=', replace)))
		{
			free(en->en);
			en->en = ft_strdup(replace, gc);
		}
		else
		{
			if (!is_contain('=', en->en))
				en->en = ft_strjoin(en->en, "=", gc);
			en->en = ft_strjoin(en->en, get_val(replace, gc), gc);
		}
		return (1);
	}
	else
		return (0);
}

char	*find_env_val(t_env **env, char *to_find, t_gc **gc)
{
	int		i;
	char	*res;
	t_env	*en;
	char	*val;

	val = NULL;
	res = NOT_FOUND;
	if (!env || !*env || !to_find)
		return (res);
	en = *env;
	while (en && !envcmp(en->en, to_find))
		en = en->next;
	if (en && envcmp(en->en, to_find))
	{
		res = FOUND_NO_VAL;
		if (is_contain('=' ,en->en))
		{
			val = get_val(en->en, gc);
			if (!ft_strlen(val))
				res = FOUND_EMPTY;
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
	t_val_var	pair;

	i = -1;
	err = 0;
	if (!args || !args[0])
		return (0);
	while (args[++i])
	{
		pair = env_pair(args[i], gc);
		err += is_valid_ident(args[i]);
		if (is_valid_ident(args[i]))
		{
			if (!find_and_replace_env(env, pair.var, args[i],
					is_valid_ident(args[i]), gc))
			{
				if (is_contain('+', args[i]))
					lst_add_back_env(env, create_env_pair(pair, gc));
				else
					lst_add_back_env(env, create_env(args[i], gc));
			}
		}
		else
			printf("invalid identifier '%s'\n", args[i]);
	}
	return (err > 0);
}
