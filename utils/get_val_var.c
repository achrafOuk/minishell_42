#include "minishell_utils.h"

char	*get_var(char *str)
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
	var = malloc(i + 1);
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

char	*get_val(char *str)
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
	while (str[i + g])
		g++;
	if (g == 0)
		return (0);
	val = malloc(g + 1);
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

t_val_var	env_pair(char *env_line)
{
	t_val_var	pair;

	pair.var = get_var(env_line);
	pair.val = get_val(env_line);
	return (pair);
}
