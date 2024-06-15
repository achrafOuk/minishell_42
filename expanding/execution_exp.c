/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_exp.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:23:20 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/15 17:01:38 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	count_expands(char *to_exp, t_gc **gc)
{
	int		i;
	int		words;
	char	*file;

	i = 0;
	words = 0;
	file = remove_quotes(to_exp, gc);
	while (file && file[i])
	{
		while (file[i] && (file[i] == ' ' || file[i] == '\t'))
			i++;
		if (file[i])
			words++;
		while (file[i] && file[i] != ' ' && file[i] != '\t')
			i++;
	}
	return (words);
}
static int	count_cmd_args(char **args, t_env **env, t_gc **gc)
{
	int		i;
	int		c;
	char	*tmp;

	i = 0;
	c = 0;
	if (!args || !*args)
		return (0);
	while (args[i])
	{
		tmp = resplace_expading(args[i], 0, gc, env);
		if (tmp && !ft_strcmp("\"\"", tmp) || !ft_strcmp("\'\'", tmp))
			c++;
		else if (ft_strlen(tmp))
			c += count_expands(tmp, gc);
		i++;
	}
	return (c);
}

char	**expand_cmd(char **args, t_env **env, t_gc **gc)
{
	char	**cmd_args;
	char	**tmp;
	char	*temp;
	int		count;
	int		i;
	int		k;
	int		j;

	i = 0;
	k = 0;
	j = -1;
	tmp = NULL;
	count = count_cmd_args(args, env, gc);
	if (!count)
		return (0);
	cmd_args = su_malloc(sizeof(char *) * (count + 1), gc);
	while (args[i])
	{
		temp = resplace_expading(args[i], 0, gc, env);
		if (!ft_strcmp("\"\"", temp) || !ft_strcmp("\'\'", temp))
			cmd_args[k++] = ft_strdup("", gc);
		if (count_expands(temp, gc) >= 1 && (remove_quotes(temp, gc)[0] == '$'))
		{
			temp = remove_quotes(temp, gc);
			tmp = js_split(temp, " 	", gc);
			while (tmp[++j])
			{
				if (ft_strcmp(tmp[j], " ") && ft_strcmp(tmp[j], "\t"))
					cmd_args[k++] = tmp[j];
			}
			j = -1;
		}
		else
			cmd_args[k++] = remove_quotes(temp, gc);
		i++;
	}
	cmd_args[k] = 0;
	return (cmd_args);
}
