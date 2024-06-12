/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 17:24:25 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/06 17:41:07 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	close_pipes_and_dup(int pipe[2], int dupped_pipe)
{
	int closed;
	int dup_pipes;

	if (!dupped_pipe)
		(closed  = 0, dupped_pipe  = 1);
	else
		(closed  = 1, dupped_pipe  = 0);
	close(pipe[closed]);
	if (dup2(pipe[dupped_pipe], dupped_pipe) == -1)
		(ft_error("cannot dup files"), exit(130));
	close(pipe[dupped_pipe]);

}
