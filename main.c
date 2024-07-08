/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/08 11:02:42 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute(t_minishell *data)
{
	int	inp;

	data->is_herdoc_opend = 0;
	if (!closed_quotes(data->input) && !closed_paranthesis(data->input))
	{
		data->tokens = get_tokens(data->input, &data->garb);
		if (data->tokens)
		{
			if (is_syntax_error(&data->tokens))
			{
				(ft_error(SYNTAX_ERR), rl_replace_line("", 0));
				data->status = 258;
			}
			else
			{
				data->cmds = parse_tokens(&data->tokens, &data->garb);
				inp = dup(STDIN);
				open_all_here_docs(&data->cmds, &data->garb, data);
				if (dup_fd(STDIN, inp))
				{
					perror("");
					data->status = 1;
					return ;
				}
				data->tree = fill_tree(data->cmds, &data->garb);
				if (data->status != 130 || !data->is_herdoc_opend)
					travel_tree(data->tree, &data->exp, &data->garb, data);
			}
		}
	}
	else
	{
		ft_error(SYNTAX_ERR);
		data->status = 258;
	}
}

void	f()
{
	system("leaks minishell");
}

int	main(int argc, char **argv, char **env)
{
	t_minishell	data;

	data.garb = NULL;
	char		*msg;

	/* atexit(f); */
	if (!isatty(0))
		return (ft_error(TTY_ERR));
	(void)argc;
	(void)argv;
	data.status = 0;
	msg = "aoukouho@minishell$ ";
	data.exp = dup_env(env, &data.garb);
	if (!find_env_val(&data.exp, "PATH", &data.garb))
	{
		if (!find_and_rep_env(&data.exp, "PATH", DEF_PATH, &data.garb))
			lst_add_back_env(&data.exp, create_env(DEF_PATH, &data.garb));
	}
	search_and_destroy(&data.exp, "OLDPWD");
	catch_signals();
	readline_and_execute(msg, &data);
	clean_all_memory(&data.garb);
	ft_error("exit\n");
	return (0);
}
