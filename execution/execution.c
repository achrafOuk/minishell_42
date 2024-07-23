/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:59:35 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/23 15:14:29 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	execute_single_cmd(t_tree *tree, t_env **env, t_gc **gc, t_minishell *data)
{
	int	status;
	int	builtin_num;
	int	is_split;

	is_split = !ft_strcmp(tree->token->str[0], "export");
	tree->token->fd_io = get_io_files(&tree->token->redirections, gc, data);
	tree->token->expressions = expandit(tree->token->str, data,
			!ft_strcmp(tree->token->str[0], "export"));
	tree->token->str = wild_cards_expand(&tree->token->expressions, gc);
	tree->token = get_cmd(tree->token, env, gc);
	if (tree->token->fd_io.err)
		return (1);
	if (dup_fd(0, tree->token->fd_io.in))
		return (1);
	if (dup_fd(1, tree->token->fd_io.out))
		return (1);
	if (!ft_2dlen(tree->token->str))
		return (0);
	builtin_num = is_builtin(tree->token);
	if (builtin_num)
		status = execute_builin(builtin_num, tree->token, data);
	else
		execute_command(tree, &status, data);
	return (status);
}

int	execute_cmd(t_tree *tree, t_env **env, t_gc **gc, t_minishell *data)
{
	int	status;

	status = 0;
	if (!tree)
		return (0);
	if (tree->token->type == WORD)
		return (execute_single_cmd(tree, env, gc, data));
	if (tree->token->type == PIPE)
		status = create_pipe(tree, env, gc, data);
	if (tree->token->type == AND || tree->token->type == OR)
	{
		status = execute_cmd(tree->left, env, gc, data);
		if ((tree->token->type == AND && status == 0)
			|| (tree->token->type == OR && status != 0))
			status = execute_cmd(tree->right, env, gc, data);
	}
	close(tree->pipe[0]);
	close(tree->pipe[1]);
	return (status);
}

void	travel_tree(t_tree *tree, t_env **env, t_gc **gc, t_minishell *data)
{
	int	stdin;
	int	stdout;

	stdin = dup(0);
	stdout = dup(1);
	if (!tree)
		return ;
	data->status = execute_cmd(tree, env, gc, data);
	if (dup2(stdin, STDIN) == -1)
		(ft_error(DUP_FAILED_ERR), exit(1));
	close(stdin);
	if (dup2(stdout, STDOUT) == -1)
		(ft_error(DUP_FAILED_ERR), exit(1));
	close(stdout);
}
