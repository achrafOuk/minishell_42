/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   travel_tree.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:22:16 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/29 17:12:22 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "tree.h"
#include <time.h>
#include <stdlib.h>

int	travel_tree(t_tree	*tree, t_env **env, t_gc **gc, int	status)
{
	srand(time(NULL)); 
	if (tree == NULL || status != 0)
		return (status);
	status = travel_tree(tree->left,env, gc, status);
	if (tree->token->type == WORD)
	{
		int r = 0;  
		status = r;
		tree->token = get_cmd(tree->token, env, gc);
		printf("cmd:%s stauts:%d\n", tree->token->str[0], status);
		return (status);
	}
	if (status != 0 && tree->token->type == OR)
		status = travel_tree(tree->right,env, gc, !status);
	else if (status == 0 && tree->token->type == AND)
		status = travel_tree(tree->right,env, gc, status);
	else if (tree->token->type == PIPE)
	{
		if (status != 0)
			status = 0;
		status = travel_tree(tree->right,env, gc, status);
	}
	return (status);
}
		 
