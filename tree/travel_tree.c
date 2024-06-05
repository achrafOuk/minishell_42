/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   travel_tree.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 14:22:16 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/05 18:30:50 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../minishell.h"

void	create_pipe(t_tree *tree)
{
	int pid;
	if (pipe(tree->pipe) == -1)
		(ft_error("cannot create pipe"), exit(130));
	if (dup2(tree->pipe[0], 0) == -1)
		(ft_error("cannot dup files"), exit(130));
	close(tree->pipe[0]);
	if (dup2(tree->pipe[1], 1) == -1)
		(ft_error("cannot dup files"), exit(130));
	close(tree->pipe[1]);
}

void	execute_single_cmd(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
{
	int pid;

	tree->token = get_cmd(tree->token, env, gc);
	pid = fork();
	if (pid == -1)
		(ft_error("cannot create pipe"), exit(130));
	if (pid == 0)
	{
		if (execve(tree->token->str[0], tree->token->str, NULL) == -1)
			(ft_error("cannot find command"), exit(127));
	}
	else
	{
		wait(NULL);
		//(close(tree->pipe[0]), close(tree->pipe[1]));
	}
}

void	execute_cmd(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
{
	if (!tree)
		return ;
	if (tree->token->type == WORD)
	{
		execute_single_cmd(tree, old_head, env, gc);
		return ;
	}
	if (tree->token->type == PIPE)
	{
		create_pipe(tree);
		//execute_cmd(tree->left, tree, env, gc);
		//gexecute_cmd(tree->right, tree, env, gc);
	}
}

void	travel_tree(t_tree *tree, t_env **env, t_gc **gc)
{
	int stdin;
	int stdout;
	if (!tree)
		return ;

	stdin = dup(0);
	stdout = dup(1);
	if (tree->token->type != WORD) 
		execute_cmd(tree, NULL, env, gc);
	else 
		;
	if (dup2(stdin, 0) == -1)
		(ft_error("cannot dup files"), exit(130));
	if (dup2(stdout, 1) == -1)
		(ft_error("cannot dup files"), exit(130));
	(close(stdin), close(stdout));
}
