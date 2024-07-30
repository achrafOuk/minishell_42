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
#include <errno.h>

char	*get_home_path(char *path, t_minishell *data)
{
	if (!path)
		path = find_env_val(&(data)->exp, "HOME", &(data)->garb);
	return (path);
}

void	update_pwds(char *new_dir, char *old_dir, t_minishell *data)
{
	setpath("PWD=", new_dir, &(data)->exp, &(data)->garb);
	setpath("OLDPWD=", old_dir, &(data)->exp, &(data)->garb);
}

int	change_dir( char *current_dir, char *new_path, t_minishell *data)
{
	int	is_freed;
	char	*path;

	is_freed = 1;
	if (chdir(new_path) == 0)
	{
		path = getcwd(NULL, 0);
		if (!path)
		{
			if (!current_dir)
				(1) && (current_dir = data->tmp_path, is_freed = 0);
			path = ft_strjoin(current_dir, "/", &(data)->garb);
			path = ft_strjoin(path, new_path, &(data)->garb);
			data->tmp_path = ft_strdup(path, &(data)->garb);
			update_pwds(path, current_dir, data);
			if (is_freed)
				free(current_dir);
			return (ft_error(CD_NO_PATH_ERR), 1);
		}
		update_pwds(path, current_dir, data);
		data->tmp_path = ft_strdup(path, &(data)->garb);
		return (free(path), free(current_dir), 0);
	}
	return (free(current_dir), ft_error(CD_NO_PATH_ERR), 1);
}

int	cd(char *path, t_minishell *data)
{
	char	*current_dir;
	char	*new_path;

	path = get_home_path(path, data);
	if (!path)
		return (ft_error(HOME_ERR), 1);
	current_dir = getcwd(NULL, 0);
	new_path = path;
	return (change_dir(current_dir, new_path, data));
}
