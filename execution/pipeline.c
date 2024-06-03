/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 14:20:58 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/01 19:56:43 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	run_cmd(t_cmd *cmd)
{
	if (execve(cmd->str[0],cmd->str ,NULL)  == -1)
	{
		ft_error("shell: error runnning the command");
		return (127);
	}
	return (0);
}

void	first_child(t_cmd *cmd, int pipes[2])
{
	close(pipes[0]);
	if (dup2(pipes[1], 1) == -1)
		(ft_error("error duping"), exit(1));
	close(pipes[1]);
	run_cmd(cmd);
}

void	second_child(t_cmd *cmd, int pipes[2])
{
	close(pipes[1]);
	if (dup2(pipes[0], 0) == -1)
		(ft_error("error duping"), exit(1));
	close(pipes[0]);
	run_cmd(cmd);
}

void	pipe_handler(t_tree *first, t_tree *second, int fds[2])
{
	int pid;
	int pid1;
	pid = fork();
	pid1 = 0;
	if (pid == -1)
		(ft_error("error duping"), exit(1));
	if (pid == 0)
		first_child(first->token, fds);
	else
	{
		pid1 = fork();
		if (pid1 == -1)
		{
			ft_error("error creating child processes");
			return ;
		}
		if (pid1 == 0)
			second_child(second->token, fds);
		(close(fds[1]), close(fds[0]));
		wait(NULL);
		waitpid(pid1, NULL, 0);
	}
}

void	run_single_cmd(t_cmd *cmd)
{
	int pid;

	pid = fork();
	if (pid == -1)
		(ft_error("error piping"), exit(1));
	if (pid == 0)
		run_cmd(cmd);
	else
		wait(NULL);
}
