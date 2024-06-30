/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/30 10:05:30 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	execute(t_minishell *data)
{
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

				//open_all_here_docs(&data->cmds, &data->garb, &data->exp);
				//show_cmds(data->cmds);
				data->tree = fill_tree(data->cmds, &data->garb);
				travel_tree(data->tree, &data->exp, &data->garb, &data->status);
				//draw_tree_hor(data->tree);
			}
		}
	}
	else
		ft_error(SYNTAX_ERR);
}

void	f()
{
	system("leaks minishell");
}

int	main(int argc, char **argv, char **env)
{
	t_minishell	data;
	char		*msg;

	/* atexit(f); */
	if (!isatty(0))
		return (ft_error(TTY_ERR));
	(void)argc;
	(void)argv;
	data.garb = NULL;
	data.status = 0;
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
