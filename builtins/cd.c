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

int    cd(char *path, t_env **env, t_gc **gc)
{
	char    *pwd;
	char    *msg;
	struct stat path_stat;

	pwd = path;
	if (!pwd)
	{
		pwd = find_env_val(env, "HOME", gc);
		if (!pwd)
		{
			ft_error("cd: NOME is not set");
			return (1);
		}
	}
	stat(pwd, &path_stat);
	if(S_ISDIR(path_stat.st_mode)== 0)
	{
		msg = ft_strjoin("cd: file is not a directory ", pwd, gc);
		ft_error(msg);
		return (1);
	}
	if (access(pwd, W_OK) != 0)
	{
		msg = ft_strjoin("cd: permission denied ", pwd, gc);
		ft_error(msg);
		return (1);
	}
	if (chdir(pwd) == -1)
	{
		msg = ft_strjoin("cd: no such file or direcory ", pwd, gc);
		ft_error(msg);
		return (1);
	}
	return (0);
}
