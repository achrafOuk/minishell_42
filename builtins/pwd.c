/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:28:14 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/27 11:27:38 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	pwd(t_minishell *data)
{
	char	*current_dir;
	int		is_freed;

	current_dir = getcwd(NULL, 0);
	is_freed = 1;
	if (current_dir == NULL)
	{
		current_dir = data->tmp_path;
		is_freed = 0;
	}
	printf("%s\n", current_dir);
	if (is_freed)
		free(current_dir);
	return (0);
}
