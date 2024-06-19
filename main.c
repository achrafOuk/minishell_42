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

void	free_array()
{
    system("leaks a.out");
}

int	main(int argc, char **argv, char **env)
{
	char	*msg;
	char	*input;
	t_token	*tokens;
	t_tree	*tree;
	t_env	*exp;
	t_cmd	*cmds;
	t_gc	*garb;

	if (!isatty(0))
	{
		ft_error("TTY Error");
		return (0);
	}
	garb = NULL;
	msg = "aoukouho@minishell$ ";
	exp = dup_env(env, &garb);
	if (!find_env_val(&exp, "PATH", &garb))
	{
		if (!find_and_rep_env(&exp, "PATH", DEF_PATH, &garb))
			lst_add_back_env(&exp, create_env(DEF_PATH, &garb));
	}
	rl_catch_signals = 0;
	signal(SIGINT, sig_handler);
	signal(SIGQUIT, sigq_handler);
	input = readline(msg);
	(void)argc;
	(void)argv;
	while (input)
	{
		if (ft_strlen(input))
			add_history(input);
		tree = NULL;
		if (!closed_quotes(input) && !closed_paranthesis(input))
		{
			tokens = get_tokens(input, &garb);
			if (tokens)
			{
				if (is_syntax_error(&tokens))
					(write(2, "syntax error\n", 14), rl_replace_line("", 0));
				else
				{
					cmds = parse_tokens(&tokens, &garb);
					open_all_here_docs(&cmds, &garb, &exp);
					fill_tree(&tree, cmds, &garb);
					travel_tree(tree, &exp, &garb);
				}
			}
		}
		else
			(write(2, "syntax error\n", 14));
		free(input);
		input = readline(msg);
	}
	clean_all_memory(&garb);
	printf("exit\n");
	return 0;
}
