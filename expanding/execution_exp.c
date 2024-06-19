/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_exp.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:23:20 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/19 16:11:19 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_quoted(char *str)
{
	int	i;

	i = 0;
	if (!ft_strlen(str))
		return (0);
	while (str[i] && (str[i] == '\'' || str[i] == '\"'))
		i++;
	if (str[i])
		return (is_inside_q(str, i));
	return (0);
}

static int	count_expands(char *to_exp)
{
	int		i;
	int		words;

	i = 0;
	words = 0;
	if (!ft_strlen(to_exp))
		return (0);
	while (to_exp && to_exp[i])
	{
		while (to_exp[i] && (to_exp[i] == ' ' || to_exp[i] == '\t'))
			i++;
		if (to_exp[i])
			words++;
		while (to_exp[i] && to_exp[i] != ' ' && to_exp[i] != '\t')
			i++;
	}
	return (words);
}

static int	count_cmd_args(char **args, t_env **env, t_gc **gc)
{
	int		i;
	int		c;
	char	*ex;

	i = -1;
	c = 0;
	while (args && args[++i])
	{
		ex = resplace_expading(args[i], 0, gc, env);
		if (ex && (!ft_strcmp("\"\"", ex) || !ft_strcmp("\'\'", ex)))
			c++;
		else
		{
			if (!ft_strcmp(ex, args[i]))
				c++;
			else
			{
				if (is_quoted(ex))
					c++;
				else
					c += count_expands(remove_quotes(ex, gc));
			}
		}
	}
	return (c);
}

void	get_expanded(char **cmd_args, int *k, char *ex, t_gc **gc)
{
	int		j;
	int		l;
	char	**tmp;

	l = *k;
	j = 0;
	if (is_quoted(ex))
		cmd_args[l++] = remove_quotes(ex, gc);
	else
	{
		ex = remove_quotes(ex, gc);
		tmp = js_split(ex, " 	", gc);
		while (tmp && tmp[j])
		{
			if (ft_strcmp(tmp[j], " ") && ft_strcmp(tmp[j], "	"))
				cmd_args[l++] = tmp[j];
			j++;
		}
	}
	*k = l;
}

char	**expand_cmd(char **args, t_env **env, t_gc **gc)
{
	char	**cmd_args;
	char	*ex;
	int		count;
	int		i;
	int		k;

	i = -1;
	k = 0;
	count = count_cmd_args(args, env, gc);
	if (!count)
		return (0);
	cmd_args = su_malloc(sizeof(char *) * (count + 1), gc);
	while (args[++i])
	{
		ex = resplace_expading(args[i], 0, gc, env);
		if (ex && !ft_strcmp("\"\"", ex) || !ft_strcmp("\'\'", ex))
			cmd_args[k++] = ft_strdup("", gc);
		else if (!ft_strcmp(ex, args[i]))
			cmd_args[k++] = remove_quotes(args[i], gc);
		else
			get_expanded(cmd_args, &k, ex, gc);
	}
	cmd_args[k] = 0;
	return (cmd_args);
}
