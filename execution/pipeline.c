/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 17:24:25 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/12 15:17:09 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	first_child(t_tree *tree, t_env **env, t_gc **gc)
{
	int	status;

	close(tree->pipe[0]);
	dup_fd(1, tree->pipe[1]);
	status = execute_cmd(tree->left, env, gc);
	exit(status);
}

void	second_child(t_tree *tree, t_env **env, t_gc **gc)
{
	int	status;

	close(tree->pipe[1]);
	dup_fd(0, tree->pipe[0]);
	status = execute_cmd(tree->right, env, gc);
	exit(status);
}

int	exit_status(t_tree *tree, int *pid)
{
	int	status;

	(close(tree->pipe[0]), close(tree->pipe[1]));
	waitpid(pid[0], NULL, 0);
	waitpid(pid[1], &status, 0);
	if (!WIFEXITED(status))
		status = 1;
	else
		status = WEXITSTATUS(status);
	return (status);
}

int	create_pipe(t_tree *tree, t_env **env, t_gc **gc)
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
		return (ft_error("fork failed: resource temporarily unavailable"));
	if (pid[0] == 0)
		first_child(tree, env, gc);
	pid[1] = fork();
	if (pid[1] == -1)
	{
		(ft_error("fork failed: resource temporarily unavailable"));
		(close(tree->pipe[0]), close(tree->pipe[1]), exit(1));
	}
	if (pid[1] == 0)
		second_child(tree, env, gc);
	status = exit_status(tree, pid);
	return (status);
}

void	dup_fd(int origin_fd, int dupped_fd)
{
	if (dupped_fd != origin_fd)
	{
		if (dup2(dupped_fd, origin_fd) == -1)
		{
			ft_error("error dupping");
			return ;
		}
		close(dupped_fd);
	}
}
