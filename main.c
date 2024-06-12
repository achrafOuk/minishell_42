/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/12 15:17:37 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_array()
{
    system("leaks a.out");
}

void	execution_parsing(t_cmd *cmds, t_gc **gc, t_env **exp)
{
	int	i;

	i = 0;
	while (cmds->str && cmds->str[i])
	{
		cmds->str[i] = resplace_expading(cmds->str[i], 0, gc, exp);
		cmds->str[i] = remove_spaces(cmds->str[i], gc);
		cmds->str[i] = remove_quotes(cmds->str[i], gc);
		// split variable $a="  a     b  "
		i++;
	}
}

int	main(int argc, char **argv, char **env)
{
	char	*msg;
	char	*input;
	t_token	*tokens;
	t_tree	*tree;
	t_env	*exp;
	t_cmd	*cmds;
	t_cmd	*tmp;
	t_cmd	*cmds_t;
	t_gc	*garb;

	garb = NULL;
	msg = "aoukouho@minishell$ ";
	exp = dup_env(env, &garb);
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
					tmp = cmds;
					while (cmds)
					{
						int i = 0;
						while (cmds->str && cmds->str[i])
						{
							cmds->str[i] = resplace_expading(cmds->str[i], 0, &garb, &exp);
							cmds->str[i] = remove_quotes(cmds->str[i], &garb);
							i++;
						}
						cmds = cmds->next;
					}
					fill_tree(&tree, tmp, &garb); 
					//travel_tree(tree, &exp, &garb);
					// draw_tree_hor(tree);
				}
			}
		}
		else
			(write(2, "syntax error\n", 14));
		input = readline(msg);
	}
	clean_all_memory(&garb);
	printf("exit\n");
	return 0;
}
