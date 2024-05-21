#include "env_ops.h"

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
	return (1);
}

int	export_print(t_env **env)
{
	t_env		*en;
	t_val_var	pair;

	if (!env || !*env)
		return (0);
	en = *env;
	re_order(&en);
	while (en)
	{
		pair = env_pair(en->en);
		ft_putstr("declare -x ");
		ft_putstr(pair.var);
		if (is_contain('=', en->en))
		{
			ft_putstr("=\"");
			ft_putstr(pair.val);
			ft_putstr("\"");
		}
		ft_putstr("\n");
		free(pair.val);
		free(pair.var);
		en = en->next;
	}
	return (1);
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

void	f()
{
	system("leaks export");
}

int main(int ac, char **av, char **env)
{
	t_env *exp;

	atexit(f);
	exp = dup_env(env);
	// export_func(&exp, av);
	while (exp)
	{
		free(exp->en);
		exp = exp->next;
	}
	
	// export_print(&exp);
}
