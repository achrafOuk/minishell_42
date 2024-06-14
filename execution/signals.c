/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/14 14:06:29 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/14 14:58:25 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_command_signal(int status)
{
	int	signal;

	signal = 0;
	if (WIFSIGNALED(status))
		return (status  + 128);
	if (!WIFEXITED(status))
		status = 1;
	else
		status = WEXITSTATUS(status);
	return (status);
}
