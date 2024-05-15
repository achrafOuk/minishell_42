/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/04 14:30:21 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/15 18:21:49 by aoukouho         ###   ########.fr       */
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
	printf("token:%s %d\n", tree->token->str, tree->token->type);
	show_tree(tree->left, level);
}

//secondary function
// printf("|");

void print_list(t_token *tokens)
{
	while (tokens)
	{
		printf("%s %d\n", tokens->str, tokens->index);
		tokens = tokens->next;
	}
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
        printf("%s%s\n", prefix, root->token->str);
        printTree(root->left, level + 1, "/ ");
        printTree(root->right, level + 1, "\\ ");
    }
}

void draw_tree_hor2(t_tree *tree, int depth, char *path, int right)
{
    // stopping condition
    if (tree== NULL)
        return;

    // increase spacing
    depth++;

    // start with right t_tree*
    draw_tree_hor2(tree->right, depth, path, 1);

    if(depth > 1)
    {
        // set | draw map
        path[depth-2] = 0;

        if(right)
            path[depth-2] = 1;
    }

    if(tree->left)
        path[depth-1] = 1;

    // print root after spacing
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

    printf("%s\n", tree->token->str);

    // vertical 5rs below
    for(int i=0; i<depth; i++)
    {
      if(path[i])
          printf("*");
      else
          printf(" ");

      for(int j=1; j<5; j++)
          printf(" ");
    }

    // go to left t_tree*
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

int	main()
{
	char	*msg;
	char	*input;
	t_token	*tokens;
	t_tree	*tree;
	t_cmd	*cmds;

	//atexit(f);
	msg = "aoukouho@minishell$ ";
	input = readline(msg);
	while (input)
	{
		add_history(input);
		tree = NULL;
		if (!closed_quotes(input) && !closed_paranthesis(input))
		{
			tokens = get_tokens(input);
			if (tokens)
			{
				if (is_syntax_error(&tokens))
					(write(2, "syntax error\n", 14));
				else
				{
					cmds = parse_tokens(&tokens);
					fill_tree(&tree, tokens);
					draw_tree_hor(tree);
					free_tokens(tokens);
				}
			}
		}
		else
			(write(2, "syntax error\n", 14));
		free(input);
		input = readline(msg);
	}
	return 0;
}
