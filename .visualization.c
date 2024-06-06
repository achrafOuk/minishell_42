/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   .visualization.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 12:51:59 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/06 13:01:48 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
