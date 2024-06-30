/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 12:53:31 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/30 09:02:46 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigd_handler(int s)
{
	(void)s;
	rl_replace_line("aoukouho@minishell$ exit", 0);
	rl_redisplay();
	exit(0);
}
