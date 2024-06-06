/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 12:53:31 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/06 13:03:25 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sig_handler(int status)
{
	(void)status;
	rl_redisplay();
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	sigq_handler(int s)
{
	(void)s;
	rl_redisplay();
}

void	sigd_handler(int s)
{
	(void)s;
	rl_replace_line("aoukouho@minishell$ exit", 0);
	rl_redisplay();
	exit(0);
}
