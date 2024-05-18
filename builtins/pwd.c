/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:28:14 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 15:39:13 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	pwd(void)
{
	char	*current_dir;
	int		is_nullable;

	current_dir = getenv("PWD");
	is_nullable = 0;
	if (!current_dir)
	{
		current_dir = getcwd(NULL, sizeof(current_dir));
		is_nullable = 1;
	}
	printf("%s\n", current_dir);
	if (is_nullable)
		free(current_dir);
	return (0);
}
