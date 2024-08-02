/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_type.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 11:13:28 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/02 09:08:04 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	path_type(char *file)
{
	struct stat	file_opt;
	int			result;

	result = (stat(file, &file_opt));
	if (S_ISDIR(file_opt.st_mode))
		return (IS_DIR);
	if (ft_strlen(file))
		file[ft_strlen(file) - 1] = 0;
	result = (stat(file, &file_opt));
	if (S_ISREG(file_opt.st_mode))
		return (-3);
	return (result);
}
