#include "minishell.h"

void	show_tree(t_tree *tree, int level)
{
	if (tree == NULL)
		return ;
	level+= 10;
	show_tree(tree->right, level);
	int i = 0;
	while (i < level)
	{
		printf(" ");
		i++;
	}
	printf("token:%s %d\n", tree->token->str[0], tree->token->type);
	show_tree(tree->left, level);
}

void print_list(t_token *tokens)
{
	while (tokens)
	{
		printf("%s %d\n", tokens->str, tokens->index);
		tokens = tokens->next;
	}
}

void	free_array()
{
    system("leaks a.out");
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
void printTree(t_tree* root, int level, char prefix[]) {
    if (root != NULL) {
        for (int i = 0; i < level; i++) {
            printf("    ");
        }
		if (root->token->str)
        	printf("%s%s\n", prefix, root->token->str[0]);
        printTree(root->left, level + 1, "/ ");
        printTree(root->right, level + 1, "\\ ");
    }
}

void draw_tree_hor2(t_tree *tree, int depth, char *path, int right)
{
    if (tree== NULL)
        return;
    depth++;
    draw_tree_hor2(tree->right, depth, path, 1);
    if(depth > 1)
    {
        path[depth-2] = 0;

        if(right)
            path[depth-2] = 1;
    }
    if(tree->left)
        path[depth-1] = 1;
    printf("\n");

    for(int i=0; i<depth-1; i++)
    {
      if(i == depth-2)
          printf("+");
      else if(path[i])
          printf("*");
      else
          printf(" ");

      for(int j=1; j<5; j++)
      if(i < depth-2)
          printf(" ");
      else
          printf("*");
    }
	if (tree->token->type < 2)
		printf("%s\n", tree->token->str[0]);
	else
    	printf("%d\n", tree->token->type);
    for(int i=0; i<depth; i++)
    {
      if(path[i])
          printf("*");
      else
          printf(" ");

      for(int j=1; j<5; j++)
          printf(" ");
    }
    draw_tree_hor2(tree->left, depth, path, 0);
}

//primary fuction
void draw_tree_hor(t_tree *tree)
{
    // should check if we don't exceed this somehow..
    char path[255] = {};

    //initial depth is 0
    draw_tree_hor2(tree, 0, path, 0);
}
void sig_handler(int status) {
	(void)status;
    rl_redisplay();
    printf("\n");
    rl_on_new_line();
    rl_replace_line("", 0);
    rl_redisplay();
}

void	sigq_handler(int s)
{
	(void)s;
	rl_redisplay();
}
void	sigd_handler(int s)
{
	(void)s;
	rl_replace_line("aoukouho@minishell$ exit", 0);
	rl_redisplay();
	exit(0);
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
					int i = 0;
					cmds_t = cmds;
					while (cmds)
					{
						while (cmds->str && cmds->str[i])
						{
							cmds->str[i] = resplace_expading(cmds->str[i], 0, &garb, &exp);
							cmds->str[i] = remove_spaces(cmds->str[i], &garb);
							cmds->str[i] = remove_quotes(cmds->str[i], &garb);
							i++;
						}
						if (cmds->str && !ft_strncmp(cmds->str[0], "export"))
							export_func(&exp, cmds->str, &garb);
						else if (cmds->str && !ft_strncmp(cmds->str[0], "unset"))
							unset(&exp, cmds->str);
						else if (cmds->str && !ft_strncmp(cmds->str[0], "env"))
							env_print(&exp);
						else
						{
							i = 0;
							while (cmds->str && cmds->str[i])
							{
								printf("|%s| ", cmds->str[i]);
								i++;
							}
							printf("\n");
							// int pid = fork();
							// int stat_loc;
							// if (pid == -1)
							// 	return (-1);
							// if (pid == 0) //inside child process
							// {
							// 	if (execve(cmds->str[0], cmds->str, env) == -1)
							// 	{
							// 		write(2, "Error!",6);
							// 		return (127);
							// 	}
							// }

							// while (waitpid(pid, &stat_loc,0) != - 1);
							// printf("stat_loc %d %d\n",stat_loc, pid);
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
