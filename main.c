/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/27 14:13:49 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	fill_and_run_tree(t_minishell *data, int *status)
{
	int	inp;

	if (data->tokens)
	{
		if (is_syntax_error(&data->tokens))
			(ft_error(SYNTAX_ERR), rl_replace_line("", 0), *status = 258);
		else
		{
			data->cmds = parse_token(&data->tokens, &data->garb);
			inp = dup(STDIN);
			open_all_here_docs(&data->cmds, &data->garb, data);
			if (dup_fd(STDIN, inp))
			{
				(perror(""), data->status = 1);
				return ;
			}
			data->tree = fill_tree(data->cmds, &data->garb);
			if (!data->hd_int)
				travel_tree(data->tree, &data->exp, &data->garb, data);
		}
	}
}

void	execute(t_minishell *data, int *status)
{
	data->is_herdoc_opend = 0;
	if (!closed_quotes(data->input) && !closed_paranthesis(data->input))
	{
		data->tokens = get_tokens(data->input, &data->garb);
		fill_and_run_tree(data, status);
	}
	else
		(ft_error(SYNTAX_ERR), data->status = 258);
}

int	main(int argc, char **argv, char **env)
{
	t_minishell	data;
	char		*msg;
	char		*tmp;

	data.garb = NULL;
	if (!isatty(0))
		return (ft_error(TTY_ERR));
	(void)argc;
	(void)argv;
	data.status = 0;
	msg = "aoukouho@minishell$ ";
	data.tmp_path = getcwd(NULL, 0);
	if (!data.tmp_path)
		return (perror(NULL), 1);
	tmp = data.tmp_path;
	data.exp = dup_env(env, &data.garb);
	add_to_garbage_collector(data.tmp_path,&data.garb);
	if (!find_env_val(&data.exp, "PATH", &data.garb))
	{
		if (!find_and_rep_env(&data.exp, "PATH", DEF_PATH, &data.garb))
			lst_add_back_env(&data.exp, create_env(DEF_PATH, &data.garb));
	}
	setpath("OLDPWD", "", &data.exp, &data.garb);
	free(tmp);
	(tcgetattr(0, &data.term), readline_and_execute(msg, &data), clean_all_memory(&data.garb));
	return (rl_clear_history(),free(data.tmp_path), ft_error("exit"), data.status);
}

