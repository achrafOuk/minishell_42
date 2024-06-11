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
						cmds->fd_io = get_io_files(&cmds->redirections);
						int fd = cmds->fd_io.in;
						if (fd != 0)
						{
							char *line = (char *)1;
							while (line)
							{
								line = get_next_line(fd);
								if (!line)
									break;
								write(cmds->fd_io.out, line, ft_strlen(line));
								free(line);
							}
						}
						cmds = cmds->next;
					}
					cmds = cmds_t;
				}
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
