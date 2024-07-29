/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setpath.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 17:43:58 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/29 17:44:01 by aoukouho         ###   ########.fr       */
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

