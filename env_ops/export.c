#include "env_ops.h"

int	find_and_replace_env(t_env **env, char *to_find, char *replace, int mode)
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
			en->en = ft_strdup(replace);
		}
		else
		{
			if (!is_contain('=', en->en))
				en->en = ft_strjoin(en->en, "=", 0);
			en->en = ft_strjoin(en->en, get_val(replace), 0);
		}
		return (1);
	}
	else
		return (0);
}

char	*find_env_val(t_env **env, char *to_find)
{
	int		i;
	char	*res;
	char	*find;
	t_env	*en;

	if (!env || !*env)
		return (NOT_FOUND);
	en = *env;
	find = ft_strjoin(to_find, "=", 1);
	if (!find)
		return (0);
	while (en && (!ft_strstr(en->en, find) && ft_strncmp(to_find, en->en)))
		en = en->next;
	if (en && ft_strstr(en->en, find))
	{
		if (!ft_strlen(ft_strstr(en->en, find)))
			res = FOUND_EMPTY;
		else
			res = ft_strdup(ft_strstr(en->en, find));
	}
	else if (en && !ft_strncmp(to_find, en->en))
		res = FOUND_NO_VAL;
	else
		res = NOT_FOUND;
	return (free(find), res);
}

int	export_func(t_env **env, char **args)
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
		pair = env_pair(args[i]);
		err += is_valid_ident(args[i]);
		if (is_valid_ident(args[i]))
		{
			if (!find_and_replace_env(env, pair.var, args[i],
					is_valid_ident(args[i])))
			{
				if (is_contain('+', args[i]))
					lst_add_back_env(env, create_env_pair(pair));
				else
					lst_add_back_env(env, create_env(args[i]));
			}
		}
		else
			printf("invalid identifier '%s'\n", args[i]);
	}
	return (err > 0);
}
