/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wild_cards_exp.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/05 16:56:51 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/22 16:20:48 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_se_wild(char *wild, char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (!str || !wild)
		return (1);
	while (str[i] && wild[i] && (wild[i] != '*') && (wild[i] == str[i]))
		i++;
	if (wild[i] && wild[i] != '*')
		return (0);
	i = ft_strlen(wild) - 1;
	j = ft_strlen(str) - 1;
	while (str[j] && wild[i] && (wild[i] != '*') && (wild[i] == str[j]))
	{
		i--;
		j--;
	}
	if (wild[i] && wild[i] != '*')
		return (0);
	return (1);
}

int	count_char(char *wild)
{
	int	c;
	int	i;

	c = 0;
	i = 0;
	while (wild[i])
	{
		c += (wild[i] != '*');
		i++;
	}
	return (c);
}

int	find_wild(char *wild, char *str)
{
	int	i;
	int	j;
	int	c;
	int	t;

	i = 0;
	j = 0;
	c = 0;
	t = 0;
	while (str && wild[i])
	{
		i += (wild[i] == '*');
		if (wild[i] && wild[i] != '*')
		{
			t = 0;
			while (str[j] && str[j] != wild[i])
				j++;
			while (wild[i] && (wild[i] != '*') && str[j] && (wild[i] == str[j]))
				t += (i++ + j++) * 0 + 1;
			c += ((!wild[i]) || wild[i] == '*') * t;
			if (wild[i])
				i++;
		}
	}
	return ((c == count_char(wild)) * (check_se_wild(wild, str)));
}

int	expand_wild_cards_counter(char *wild, char *dir)
{
	DIR				*d;
	struct dirent	*files;
	int				count;
	int				search_hiddens;

	if (!wild || !dir)
		return (0);
	count = 0;
	search_hiddens = (wild[0] == '.');
	d = opendir(dir);
	if (d)
	{
		files = readdir(d);
		while (files)
		{
			if (search_hiddens)
				count += (find_wild(wild, files->d_name));
			else
				count += (find_wild(wild, files->d_name)
						* !(files->d_name[0] == '.'));
			files = readdir(d);
		}
		closedir(d);
	}
	return (count);
}

char	**expand_wild_cards(char *wild, char *dir, t_gc **gc)
{
	DIR				*d;
	char			**res;
	struct dirent	*files;
	int				i;

	i = expand_wild_cards_counter(wild, dir);
	if (i == 0)
	{
		res = su_malloc(sizeof(char *) * (2), gc);
		res[0] = ft_strdup(wild, gc);
		res[1] = 0;
		return (res);
	}
	res = su_malloc(sizeof(char *) * (i + 1), gc);
	i = 0;
	d = opendir(dir);
	if (d && res)
	{
		files = readdir(d);
		while (files)
		{
			if ((find_wild(wild, files->d_name) && wild[0] == '.')
				|| (find_wild(wild, files->d_name) && files->d_name[0] != '.'))
				res[i++] = ft_strdup(files->d_name, gc);
			files = readdir(d);
		}
		closedir(d);
		res[i] = 0;
	}
	return (res);
}
