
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

void	execute_cmd(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc);

void	create_pipe(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
{
	int pid;
	int stdin;
	int stdout;

	stdin = dup(0);
	stdout = dup(1);
	if (pipe(tree->pipe) == -1)
		(ft_error("cannot create pipe"), exit(130));
	pid = fork();
	if (pid == -1)
		(ft_error("cannot create pipe"), exit(130));
	if (pid == 0)
	{
		close(tree->pipe[0]);
		if (dup2(tree->pipe[1], 1) == -1)
			(ft_error("cannot dup files"), exit(130));
		close(tree->pipe[1]);
		execute_cmd(tree->left, tree, env, gc);
		exit(0);
	}
	else
	{
		close(tree->pipe[1]);
		if (dup2(tree->pipe[0], 0) == -1)
			(ft_error("cannot dup files"), exit(130));
		close(tree->pipe[0]);
		execute_cmd(tree->right, tree, env, gc);
		while (wait(NULL) == -1)
			;
		if (dup2(stdin, 0) == -1)
			(ft_error("cannot dup files"), exit(130));
		close(stdin);
		if (dup2(stdout, 1) == -1)
			(ft_error("cannot dup files"), exit(130));
		close(stdout);

	}
}

int	execute_single_cmd(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
{
	int pid;

	pid = fork();
	if (pid == -1)
		(ft_error("cannot create pipe"), exit(130));
	if (pid == 0)
	{
		printf("hel");
		tree->token = get_cmd(tree->token, env, gc);
		if (execve(tree->token->str[0], tree->token->str, NULL) == -1)
			(ft_error("cannot find command"), exit(127));
	}
	else
	{
		wait(NULL);
	}
	return (0);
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
		create_pipe(tree, tree, env, gc);
}

void	travel_tree(t_tree *tree, t_env **env, t_gc **gc)
{
	if (!tree)
		return ;
	if (tree->token->type != WORD) 
		execute_cmd(tree, NULL, env, gc);
	else 
		execute_single_cmd(tree, NULL, env, gc);
}



