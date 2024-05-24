/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 15:47:35 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	cd(char *path)
{
	char	*pwd;
	char	*msg;

	pwd = path;
	if (!pwd)
	{
		pwd = getenv("HOME");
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
