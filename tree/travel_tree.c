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

/*int	travel_right(t_tree	*tree, t_env **env, t_gc **gc, int	status)
{
	if (status != 0 && tree->token->type == OR)
		status = travel_tree(tree->right,env, gc, !(status));
	else if (status == 0 && tree->token->type == AND)
		status = travel_tree(tree->right,env, gc, status);
	return (status);
}*/

int	travel(t_tree	*tree, t_env **env, t_gc **gc, int status, int pipes[2])
{
	if (tree == NULL || status != 0)
		return (close(pipes[0]), close(pipes[1]),status);
	if (tree->token->type == PIPE)
	{
		if (pipe(pipes) == -1)
			return (1);
		if (tree->left->token->type == PIPE)
			travel(tree->left, env, gc,  status, pipes);
		if (tree->right && tree->right->token->type == PIPE)
			travel(tree->right, env, gc,  status, pipes);
		if (tree->left->token->type == WORD && (tree->right && tree->right->token->type == WORD))
			pipe_handler(tree->left, tree->right, pipes);
		else if (tree->left->token->type == WORD && !tree->right)
			first_child(tree->left->token, pipes);
		(close(pipes[0]), close(pipes[1]));
	}
	return (status);
}

void	find_cmd(t_tree	*tree, t_env **env, t_gc **gc)
{
	if (!tree)
		return ;
	find_cmd(tree->left, env, gc);
	tree->token = get_cmd(tree->token, env, gc);
	find_cmd(tree->right, env, gc);
}

int	travel_tree(t_tree	*tree, t_env **env, t_gc **gc, int	status)
{
	int pipes[2];
	find_cmd(tree, env, gc);
	(void)status;
	(void)pipes;
	travel(tree, env, gc, status, pipes);
	return (0);
}
