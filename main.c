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
					cmds_t = cmds;
					open_all_here_docs(&cmds, &garb, &exp);
					while (cmds)
					{
						while (cmds->redirections)
						{
							if (cmds->redirections->token == HERE_DOC)
								printf("|%d|\n", cmds->redirections->fd);
							cmds->redirections = cmds->redirections->next;
						}
						
						// if (cmds->str && !ft_strncmp(cmds->str[0], "export"))
						// 	export_func(&exp, cmds->str, &garb);
						// else if (cmds->str && !ft_strncmp(cmds->str[0], "unset"))
						// 	unset(&exp, cmds->str);
						// else if (cmds->str && !ft_strncmp(cmds->str[0], "env"))
						// 	env_print(&exp);
						// else
						// {
						// 	int i = 0;
						// 	while (cmds->str && cmds->str[i])
						// 	{
						// 		execution_parsing(cmds, &garb, &exp);
						// 		printf("|%s|\n", cmds->str[i]);
						// 		i++;
						// 	}
							
						// 	// int i = 0;
						// 	// int pid = fork();
						// 	// int stat_loc;
						// 	// if (pid == -1)
						// 	// 	return (-1);
						// 	// if (pid == 0) //inside child process
						// 	// {
						// 	// 	if (cmds->str && execve(cmds->str[0], cmds->str, env) == -1)
						// 	// 	{
						// 	// 		write(2, "Error!",6);
						// 	// 		return (127);
						// 	// 	}
						// 	// }
						// 	// while (waitpid(pid, &stat_loc,0) != - 1);
						// 	// printf("stat_loc %d %d\n",stat_loc, pid);
						// }
						cmds = cmds->next;
					}
					cmds = cmds_t;
				}
				// fill_tree(&tree, cmds, &garb);
				// draw_tree_hor(tree);
			}
		}
		else
			(write(2, "syntax error\n", 14));
		free(input);
		input = readline(msg);
	}
	clean_all_memory(&garb);
	return 0;
}
