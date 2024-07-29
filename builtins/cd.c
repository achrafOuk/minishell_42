/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/29 15:35:45 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	setpath(char *key, char *value, t_env **env, t_gc **gc)
{
	char	*path;
	char	**result;

	path = ft_strjoin(key, value, gc);
	result = ft_split(path, "", gc);
	export_func(env, result, gc);
}

int	cd(char *path, t_minishell *data)
{
	char *current_dir;
	char *new_path;
	int is_freed;

	if (!path)
	{
		path = find_env_val(&(data)->exp, "HOME", &(data)->garb);
		if (!path)
			return (perror(NULL), 1);
	}
	current_dir = getcwd(NULL, 0);
	new_path = path;
	is_freed = 1;
	if (chdir(new_path) == 0)
	{
		path = getcwd(NULL, 0);
		if (!path)
		{
			if (!current_dir)
			{
				current_dir = data->tmp_path;
				is_freed = 0;
			}
			path = ft_strjoin(current_dir, "/", &(data)->garb);
			path = ft_strjoin(path, new_path, &(data)->garb);
			data->tmp_path = ft_strdup(path, &(data)->garb);
			if (is_freed)
				free(current_dir);
			return (perror(NULL), 1);
		}
		setpath("PWD=", path, &(data)->exp, &(data)->garb);
		setpath("OLDPWD=", current_dir, &(data)->exp, &(data)->garb);
		data->tmp_path = ft_strdup(path, &(data)->garb);
		free(path);free(current_dir);
		return (0);
	}
	else
	{
		free(current_dir);
		return (perror(NULL), 1);
	}
	return (0);
}