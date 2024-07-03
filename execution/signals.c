/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/14 14:06:29 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/03 10:11:24 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_command_signal(int status)
{
	if (WIFSIGNALED(status))
	{
		if (status == SIGQUIT)
			printf("Quit: 3");
		printf("\n");
		return (status + 128);
	}
	if (!WIFEXITED(status))
		status = 1;
	else
		status = WEXITSTATUS(status);
	return (status);
}
