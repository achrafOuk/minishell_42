/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/27 19:56:50 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
			ft_error("cd: NOME is not set");
			return (1);
		}
	}
	if (chdir(pwd) == -1)
	{
		msg = ft_strjoin("cd: no such file or direcory", pwd, 0);
		ft_error(msg);
		return (1);
	}
	return (0);
}
