#include "expander.h"

int	env_print(t_env **env)
{
	t_env	*en;

	if (!env || !*env)
		return (0);
	en = *env;
	while (en)
	{
		ft_putstr(en->en, 1);
		ft_putstr("\n", 1);
		en = en->next;
	}
	return (1);
}

char	*find_env_var(t_env **env, char *to_find)
{
	int		i;
	char	*res;
	char	*find;
	t_env	*en;

	if (!env || !*env)
		return (0);
	en = *env;
	find = ft_strjoin(to_find, "=");
	while (en && !ft_strstr(en->en, find))
		en = en->next;
	res = ft_strdup(ft_strstr(en->en, find));
	if (!res)
		return (0);
	free(find);
	return (res);
}

t_env	*dup_env(char **env)
{
	int		i;
	t_env	*res;

	i = 0;
	res = NULL;
	if (!env || !*env)
		return (0);
	while (env[i])
	{
		lst_add_back_env(&res, create_env(env[i]));
		i++;
	}
	return (res);
}

int	export_func(t_env **env, char **args)
{
	int	i;

	i = 0;
	if (!args[0] || !args)
		return (0);
	while (args[i])
	{
		if (is_valid_ident(args[i]))
			lst_add_back_env(env, create_env(args[i]));
		else
			printf("invalid identifier '%s'\n", args[i]);
		i++;
	}
	return (1);
}

int main(int ac, char **av, char **env)
{
	t_env *exp;

	exp = dup_env(env);
	export_func(&exp, av);
	//char c=["abc="];
	export_func(&exp, av);
	re_order(&exp);
	env_print(&exp);
}
