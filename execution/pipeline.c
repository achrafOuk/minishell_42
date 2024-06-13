/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 17:24:25 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/12 15:17:09 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	dup_fd(int origin_fd, int dupped_fd)
{
	if (dupped_fd != origin_fd)
	{
		if (dup2(dupped_fd, origin_fd) == -1)
		{
			ft_error("error dupping");
			return ;
		}
		close(dupped_fd);
	}
}
