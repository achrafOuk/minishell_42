/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   files_func.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/08 15:25:29 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/10 11:55:54 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_write_perm(char *file)
{
	struct stat	file_opt;

	if (access(file, F_OK) != 0)
		return (NOT_FOUND);
	stat(file, &file_opt);
	if (file_opt.st_mode > 32000)
		return (IS_DIR);
	else
	{
		if (access(file, W_OK) == 0)
			return (OK_F);
		return (NO_PERMISSIONS);
	}
}

int	check_read_perm(char *file)
{
	struct stat	file_opt;

	if (access(file, F_OK) != 0)
		return (NOT_FOUND);
	stat(file, &file_opt);
	if (access(file, R_OK) == 0)
		return (OK_F);
	else
		return (NO_PERMISSIONS);
}
