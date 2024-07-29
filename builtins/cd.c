/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/29 14:56:31 by aerrfig          ###   ########.fr       */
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
	

	if (!path)
	{
		path = find_env_val(&(data)->exp, "HOME", &(data)->garb);
		if (!path)
			return (perror(NULL), 1);
	}
	current_dir = getcwd(NULL, 0); 
	if (chdir(path) == 0)
	{
		printf ("current dir %s\n", current_dir);
		path = getcwd(NULL, 0);
		if (!path)
		{
			printf ("JS is bad\n");
			return (1);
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
