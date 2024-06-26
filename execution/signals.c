/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/14 14:06:29 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/26 18:50:54 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_command_signal(int status)
{
	if (WIFSIGNALED(status))
	{
		if (status == SIGQUIT)
			printf("Quit 3\n");
		else if (status == SIGINT)
			printf("\n");
		return (status + 128);
	}
	if (!WIFEXITED(status))
		status = 1;
	else
		status = WEXITSTATUS(status);
	return (status);
}
