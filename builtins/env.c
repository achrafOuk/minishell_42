/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:28:09 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/16 17:09:34 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	print_env(char **env)
{
	int 	i;
	char	**env_variable;

	i = 0;
	while (env && env[i])
	{
		env_variable = js_split(env[i], "=");
		if (!env_variable)
			return (0);
		if (env_variable[2] && ft_strcmp(env_variable[2], ""))
		{
			printf("%s\n", env[i]);
		}
		free_2d(env_variable);
		i++;
	}
	return (0);
}
