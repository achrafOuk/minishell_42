/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_and_signals.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/30 09:04:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/01 12:34:08 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_is_executing;

void	catch_signals(void)
{
	rl_catch_signals = 0;
	signal(SIGINT, sig_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	sig_handler(int status)
{
	(void)status;
	if (g_is_executing)
		return ;
	rl_redisplay();
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	sigq_handler(int s)
{
	(void)s;
	if (g_is_executing)
	{
		ft_putstr("Quit: 3\n");
		return ;
	}
	rl_redisplay();
}

void	readline_and_execute(char *msg, t_minishell *data)
{
	char	**result;
	int	i;

	data->input = readline(msg);
	while (data->input)
	{
		if (ft_strlen(data->input))
			add_history(data->input);
		data->tree = NULL;
		g_is_executing = 1;
		//execute(data);
		g_is_executing = 0;
		result = expandit(data->input, *data);
		i = 0;
		while (result && result[i])
		{
			printf("%s\n", result[i++]);
		}
		free(data->input);
		data->input = readline(msg);
	}
}
