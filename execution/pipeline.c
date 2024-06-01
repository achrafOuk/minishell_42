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
	int	pid;
	int	exit_status;

	pid = fork();
	if (pid == 0)
	{
		if (execve(cmd->str[0],cmd->str ,NULL)  == -1)
			return (127);
	}
	waitpid(pid, &exit_status, 0);
	exit (127);
}

void	first_child(t_cmd *cmd)
{
	int infile;

	while (cmd->redirections && cmd->redirections->next)
		cmd->redirections = cmd->redirections->next;
	infile  = open(cmd->redirections->file_name, O_RDONLY);
	if (infile == -1)
	{
		ft_error("No such file or directory");
		exit(1);
	}
	if (dup2(infile, 0) == -1)
	{
		ft_error("cannot dup the file");
		exit(1);
	}
	run_cmd(cmd);
}

void	second_child(t_cmd *cmd)
{
	int outfile;
	int permission;

	if (!cmd)
		return ;
	while (cmd->redirections && cmd->redirections->next)
	{
		permission = O_CREAT | O_WRONLY;
		if (cmd->redirections->token == APPEND)
			permission |=  O_APPEND;
		else
			permission |= O_TRUNC;
		outfile  = open(cmd->redirections->file_name, permission);
		if (outfile != -1)
		{
			write(outfile, "",1);
			close(outfile);
		}
		cmd->redirections = cmd->redirections->next;
	}
	permission = O_CREAT | O_WRONLY;
	if (cmd->redirections->token == APPEND)

		permission |=  O_APPEND;
	else
		permission |= O_TRUNC;
	outfile  = open(cmd->redirections->file_name, permission);
	run_cmd(cmd);
}

void	pipe_handler(t_tree *first, t_tree *second)
{
	/*int stdin = dup(0);
	int stdout = dup(1);
	int stderr = dup(2);*/
	int fds[2];
	int pid;
	int pid1;
	printf("error:\n");
	if (pipe(fds) == - 1)
	{
		ft_error("error creating the pipe");
		return ;
	}
	pid = fork();
	pid1 = 0;
	if (pid == -1)
	{
		ft_error("error creating child processes");
		return ;
	}
	if (pid == 0)
		first_child(first->token);
	else
	{
		pid1 = fork();
		if (pid1 == -1)
		{
			ft_error("error creating child processes");
			return ;
		}
		if (pid1 == 0 && second != NULL)
		{
			second_child(second->token);
		}
	}
	waitpid(pid, NULL, 0);
	waitpid(pid1, NULL, 0);
}
