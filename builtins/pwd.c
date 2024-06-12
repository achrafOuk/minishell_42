/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:28:14 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/12 16:12:38 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	pwd(void)
{
	char	*current_dir;

	current_dir = getcwd(NULL, sizeof(current_dir));
	printf("%s\n", current_dir);
	free(current_dir);
	return (0);
}
