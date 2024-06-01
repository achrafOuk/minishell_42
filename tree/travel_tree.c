/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   travel_tree.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:22:16 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/01 19:52:45 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../minishell.h"
#include <time.h>

int	travel_right(t_tree	*tree, t_env **env, t_gc **gc, int	status)
{
	if (status != 0 && tree->token->type == OR)
		status = travel_tree(tree->right,env, gc, !(status));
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

int	travel_tree(t_tree	*tree, t_env **env, t_gc **gc, int	status)
{
	srand(time(NULL)); 
	if (tree == NULL || status != 0)
		return (status);
	printf("travel:%d\n",tree->token->type == PIPE);
	if (tree->token->type == PIPE)
	{
		pipe_handler(tree->right, tree->left);
	}
	status = travel_tree(tree->left,env, gc, status);
	if (tree->token->type == WORD)
	{
		int r = 0;  
		status = r;
		tree->token = get_cmd(tree->token, env, gc);
		printf("cmd:%s stauts:%d\n", tree->token->str[0], status);
		return (status);
	}
	status = travel_right(tree, env, gc, status);
	return (status);
}
	
