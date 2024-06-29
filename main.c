/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/20 16:30:35 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	catch_signals(void)
{
	rl_catch_signals = 0;
	signal(SIGINT, sig_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	show_cmds(t_cmd *cmds)
{
	int	i;

	i = 0;
	if (!cmds)
		return ;
	while (cmds)
	{
		i = 0;
		printf("SEPARATOR: {%d}\n", cmds->type);
		printf("CMDS: [");
		while (cmds->str && cmds->str[i])
			printf(" %s ,", cmds->str[i++]);
		printf("]\n");
		printf("REDIRECTIONS: [");
		while (cmds->redirections)
		{
			printf("{%s , %d} - ", cmds->redirections->file_name, cmds->redirections->token);
			cmds->redirections = cmds->redirections->next;
		}
		printf("]\n\n=============\n\n");
		cmds = cmds->next;
	}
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

				//open_all_here_docs(&data->cmds, &data->garb, &data->exp);
				//show_cmds(data->cmds);
				data->tree = fill_tree(data->cmds, &data->garb);
				//travel_tree(data->tree, &data->exp, &data->garb);
				draw_tree_hor(data->tree);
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
		is_executing = 1;
		execute(data);
		is_executing = 0;
		//char	**expression_expanding(char *exp, t_env **env, t_gc **gc);
		char **result = expandit(data->input, &data->garb, &data->exp);
		int i = 0;
		while (result && result[i])
		{
			printf("exp %s\n", result[i++]); 
		}
		/* while(*result != NULL) */
		/* { */
		/* 	printf("exp %s\n", *result); */
		/* 	result++; */
		/* } */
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
