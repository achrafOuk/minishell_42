/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:59:35 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/06 17:54:59 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

/*void	create_pipe(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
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
		close_pipes_and_dup(tree->pipe, 1);
		execute_cmd(tree->left, tree, env, gc);
	}
	else
	{
		close_pipes_and_dup(tree->pipe, 0);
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
	int status;

	pid = fork();
	if (pid == -1)
		(ft_error("cannot create pipe"), exit(130));
	if (pid == 0)
	{
		tree->token = get_cmd(tree->token, env, gc);
		if (execve(tree->token->str[0], tree->token->str, NULL) == -1)
			(ft_error("cannot find command"), exit(127));
	}
	else
		waitpid(pid, &status, 0);
	printf ("status:%d\n",status);
	return (status);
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
*/
