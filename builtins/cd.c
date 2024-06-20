/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/19 13:36:01 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_dir(char *path, t_gc **gc)
{
	struct stat	path_stat;
	char		*msg;

	stat(path, &path_stat);
	if (S_ISDIR(path_stat.st_mode) == 0)
	{
		msg = ft_strjoin(CD_NO_DIR_ERR, path, gc);
		ft_error(msg);
		return (1);
	}
	return (0);
}

int	is_dir_accessible(char *path, t_gc **gc)
{
	char	*msg;

	if (access(path, X_OK))
	{
		msg = ft_strjoin(CD_PER_ERR, path, gc);
		ft_error(msg);
		return (1);
	}
	return (0);
}

int	is_path_exists(char *path, t_gc **gc)
{
	char	*msg;

	if (chdir(path) == -1)
	{
		msg = ft_strjoin(CD_PATH_NOT_FOUND_ERR, path, gc);
		ft_error(msg);
		return (1);
	}
	return (0);
}

int	cd(char *path, t_env **env, t_gc **gc)
{
	char	*pwd;
	char	*msg;

	pwd = path;
	if (!pwd)
	{
		pwd = find_env_val(env, "HOME", gc);
		if (!pwd)
		{
			ft_error(HOME_ERR);
			return (1);
		}
	}
	if (is_dir(pwd, gc))
		return (1);
	if (is_dir_accessible(pwd, gc))
		return (1);
	if (is_path_exists(pwd, gc))
		return (1);
	return (0);
}
