/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/28 19:30:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/01 19:52:57 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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


int	main(int argc, char **argv, char **env)
{
	char	*msg;
	char	*input;
	t_token	*tokens;
	t_tree	*tree;
	t_env	*exp;
	t_cmd	*cmds;
	t_cmd	*tmp;
	t_gc	*garb;

	garb = NULL;
	msg = "aoukouho@minishell$ ";
	exp = dup_env(env, &garb);
	re_order(&exp);
	input = readline(msg);
	(void)argc;
	(void)argv;
	/* atexit(f); */
	while (input)
	{
		if (input && ft_strcmp(input, "\n"))
			add_history(input);
		tree = NULL;
		if (!closed_quotes(input) && !closed_paranthesis(input))
		{
			tokens = get_tokens(input, &garb);
			if (tokens)
			{
				if (is_syntax_error(&tokens))
					(write(2, "syntax error\n", 14));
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
							//printf("cmd: %s\n", cmds->str[i]);
							i++;
						}
						//printf("------------------\n");
						cmds = cmds->next;
					}
					/* //printf("\n-------------------\n"); */
					fill_tree(&tree, tmp, &garb); 
					travel_tree(tree, &exp,&garb, 0);
					if (tree && tree->token->type == WORD)
						run_single_cmd(tree->token);
					else 
						draw_tree_hor(tree);
					//draw_tree_hor(tree);
					/* //draw_tree_hor(tree); */
					/*  */
					/* //printf("\n-------------------\n"); */
					//printf("%d\n", travel_tree(tree,&exp,&garb, 0));
					/* //printf("\n"); */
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
