/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 17:24:25 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/01 17:19:07 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	first_child(t_tree *tree, t_env **env, t_gc **gc, t_minishell *data)
{
	int	status;

	close(tree->pipe[0]);
	dup_fd(1, tree->pipe[1]);
	status = execute_cmd(tree->left, env, gc, data);
	exit(status);
}

void	second_child(t_tree *tree, t_env **env, t_gc **gc, t_minishell *data)
{
	int	status;

	close(tree->pipe[1]);
	dup_fd(0, tree->pipe[0]);
	status = execute_cmd(tree->right, env, gc, data);
	exit(status);
}

int	exit_status(t_tree *tree, int *pid)
{
	int	status;

	(close(tree->pipe[0]), close(tree->pipe[1]));
	waitpid(pid[0], NULL, 0);
	waitpid(pid[1], &status, 0);
	status = get_command_signal(status);
	return (status);
}

int	create_pipe(t_tree *tree, t_env **env, t_gc **gc, t_minishell *data)
{
	int	pid[2];
	int	status;

	if (pipe(tree->pipe) == -1)
	{
		ft_error("cannot create pipe");
		return (1);
	}
	pid[0] = fork();
	if (pid[0] == -1)
		return (ft_error(FORK_FAILED));
	if (pid[0] == 0)
		first_child(tree, env, gc, data);
	pid[1] = fork();
	if (pid[1] == -1)
	{
		(ft_error(FORK_FAILED));
		(close(tree->pipe[0]), close(tree->pipe[1]), exit(1));
	}
	if (pid[1] == 0)
		second_child(tree, env, gc, data);
	status = exit_status(tree, pid);
	return (status);
}

int	dup_fd(int origin_fd, int dupped_fd)
{
	if (dupped_fd != origin_fd)
	{
		if (dup2(dupped_fd, origin_fd) == -1)
		{
			ft_error("error dupping");
			return (1);
		}
		close(dupped_fd);
	}
	return (0);
}
