/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/19 17:14:26 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	catch_signals(void)
{
	rl_catch_signals = 0;
	signal(SIGINT, sig_handler);
	signal(SIGQUIT, sigq_handler);
}

void	execute(t_minishell *data)
{
	if (!closed_quotes(data->input) && !closed_paranthesis(data->input))
	{
		data->tokens = get_tokens(data->input, &data->garb);
		if (data->tokens)
		{
			if (is_syntax_error(&data->tokens))
				(ft_error(SYNTAX_ERR), rl_replace_line("", 0));
			else
			{
				data->cmds = parse_tokens(&data->tokens, &data->garb);
				open_all_here_docs(&data->cmds, &data->garb, &data->exp);
				fill_tree(&data->tree, data->cmds, &data->garb);
				travel_tree(data->tree, &data->exp, &data->garb);
			}
		}
	}
	else
		ft_error(SYNTAX_ERR);
}

void	readline_and_execute(char *msg, t_minishell *data)
{
	data->input = readline(msg);
	while (data->input)
	{
		if (ft_strlen(data->input))
			add_history(data->input);
		data->tree = NULL;
		execute(data);
		free(data->input);
		data->input = readline(msg);
	}
}

int	main(int argc, char **argv, char **env)
{
	t_minishell	data;
	char		*msg;

	if (!isatty(0))
		return (ft_error(TTY_ERR));
	(void)argc;
	(void)argv;
	data.garb = NULL;
	msg = "aoukouho@minishell$ ";
	data.exp = dup_env(env, &data.garb);
	if (!find_env_val(&data.exp, "PATH", &data.garb))
	{
		if (!find_and_rep_env(&data.exp, "PATH", DEF_PATH, &data.garb))
			lst_add_back_env(&data.exp, create_env(DEF_PATH, &data.garb));
	}
	catch_signals();
	readline_and_execute(msg, &data);
	clean_all_memory(&data.garb);
	printf("exit\n");
	return (0);
}
