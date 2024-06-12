/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/12 20:13:07 by aerrfig          ###   ########.fr       */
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
	t_io_fd	or_fd;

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
						open_all_here_docs(&cmds, &garb, &exp);
						cmds->fd_io = get_io_files(&cmds->redirections);
						or_fd.in = dup(0);//3
						or_fd.out = dup(1); // 4
						printf("stdin:%d stdout:%d\n",cmds->fd_io.in, cmds->fd_io.out);
						if (cmds->fd_io.in != 0)
						{
							dup2(cmds->fd_io.in, 0);
							close(cmds->fd_io.in);
						}
						if (cmds->fd_io.out != 1)
						{
							dup2(cmds->fd_io.out, 1);
							close(cmds->fd_io.out);
						}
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
					travel_tree(tree, &exp, &garb);
					dup2(or_fd.in, 0);
					dup2(or_fd.out, 1);
					close(or_fd.in);
					close(or_fd.out);
					//draw_tree_hor(tree);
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
