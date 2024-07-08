/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 14:09:32 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/01 12:38:57 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <sys/fcntl.h>

int	get_tmp_file()
{
	int	tmp_fd;

	tmp_fd = open("/tmp/tmp", O_CREAT | O_WRONLY);
	unlink("/tmp/tmp");
	return (tmp_fd);
}

void	execute_command(t_tree *tree, int *status, t_minishell *data)
{
	char	*error;
	char	*line;
	int		pid;
	int		fd;

	pid = fork();
	if (pid == -1)
	{
		perror("");
		return ;
	}
	if (pid == 0)
	{
		if (tree->token->fd_io.is_here_doc && tree->token->fd_io.is_expandable)
		{
			fd = get_tmp_file();
			if (fd == -1)
			{
				perror("error:");
				return ;
			}
			line = get_next_line(0, &data->garb);
			while (line)
			{
				line = replace_exp(line, 0, *data, 1)[0];
				write(fd, line, ft_strlen(line));
				line = get_next_line(0, &data->garb);
			}
			close(fd);
		}
		if (execve(tree->token->str[0], tree->token->str,
				env_to_arr(&data->exp, &data->garb)) == -1)
		{
			(close(tree->pipe[0]), close(tree->pipe[1]));
			error = ft_strjoin("cannot find command:", tree->token->str[0], &data->garb);
			(ft_error(error), exit(127));
		}
	}
	else
	{
		while (waitpid(pid, status, 0) != -1)
			;
		*status = get_command_signal(*status);
	}
}
