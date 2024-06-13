/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:59:35 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/13 19:14:27 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	execute_single_cmd(t_tree *tree, t_env **env, t_gc **gc)
{
	int	status;
	int	builtin_num;

	status = 0;
	tree->token = get_cmd(tree->token, env, gc);
	tree->token->fd_io = get_io_files(&tree->token->redirections);
	dup_fd(0, tree->token->fd_io.in);
	dup_fd(1, tree->token->fd_io.out);
	builtin_num = is_builtin(tree->token);
	if (builtin_num)
		status = execute_builin(builtin_num, tree->token, env, gc);
	else
		execute_command(tree, &status);
	return (status);
}

int	execute_cmd(t_tree *tree, t_env **env, t_gc **gc)
{
	int	status;

	status = 0;
	if (!tree)
		return (0);
	if (tree->token->type == WORD
		&& tree->token->str && ft_strlen(tree->token->str[0]))
		return (execute_single_cmd(tree, env, gc));
	if (tree->token->type == PIPE)
		status = create_pipe(tree, env, gc);
	if (tree->token->type == AND || tree->token->type == OR)
	{
		status = execute_cmd(tree->left, env, gc);
		if ((tree->token->type == AND && status == 0)
			|| (tree->token->type == OR && status != 0))
			status = execute_cmd(tree->right, env, gc);
	}
	close(tree->pipe[0]);
	close(tree->pipe[1]);
	return (status);
}

void	travel_tree(t_tree *tree, t_env **env, t_gc **gc)
{
	int	stdin;
	int	stdout;

	stdin = dup(0);
	stdout = dup(1);
	if (!tree)
		return ;
	execute_cmd(tree, env, gc);
	if (dup2(stdin, 0) == -1)
		(ft_error("cannot dup files"), exit(1));
	close(stdin);
	if (dup2(stdout, 1) == -1)
		(ft_error("cannot dup files"), exit(1));
	close(stdout);
}
