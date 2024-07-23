/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_and_signals.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/30 09:04:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/23 15:21:06 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	g_exc;

void	catch_signals(void)
{
	rl_catch_signals = 0;
	signal(SIGINT, sig_handler);
	signal(SIGQUIT, sigq_handler);
}

void	sigq_handler(int status)
{
	(void)status;
	return ;
}

void	sig_handler(int status)
{
	(void)status;
	if (g_exc == 1)
		return ;
	else if (g_exc == 2)
	{
		g_exc = -1;
		close(STDIN);
		return ;
	}
	g_exc = -1;
	rl_redisplay();
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	readline_and_execute(char *msg, t_minishell *data)
{
	catch_signals();
	data->input = readline(msg);
	while (data->input)
	{
		if (ft_strlen(data->input))
			add_history(data->input);
		data->tree = NULL;
		if (g_exc < 0)
		{
			data->status = 1;
			data->hd_int = 1;
		}
		g_exc = 1;
		execute(data, &data->status);
		tcsetattr(0, TCSANOW, &data->term);
		g_exc = 0;
		free(data->input);
		data->input = readline(msg);
	}
}

int	hd_open(char *del, t_minishell *data)
{
	char	*input;
	int		write_fd;
	int		read_fd;
	char	*tmp;

	unlink("/tmp/here_doc");
	write_fd = open("/tmp/here_doc", O_CREAT | O_RDWR, 0777);
	read_fd = open("/tmp/here_doc", O_RDONLY);
	if (write_fd < 0 || read_fd < 0)
		return (ft_error("error encountered when opening here_docs"), -1);
	unlink("/tmp/here_doc");
	catch_signals();
	(1) && (g_exc = 2, input = readline("heredoc> "));
	while (input && ft_strncmp(input, del))
	{
		tmp = input;
		write(write_fd, input, ft_strlen(input));
		write(write_fd, "\n", 1);
		free(tmp);
		input = readline("heredoc> ");
	}
	data->status = ((g_exc >= 0) * data->status) + (g_exc < 0);
	data->hd_int = ((g_exc >= 0) * data->hd_int) + (g_exc < 0);
	g_exc = 1;
	return (close(write_fd), read_fd);
}
