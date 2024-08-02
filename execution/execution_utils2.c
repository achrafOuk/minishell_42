/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 14:09:32 by aoukouho          #+#    #+#             */
/*   Updated: 2024/08/02 09:07:18 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <unistd.h>

t_io_file	get_tmp_file(void)
{
	t_io_file	fds;

	unlink("/tmp/tmp");
	fds.write_file = open("/tmp/tmp", O_CREAT | O_WRONLY, 0777);
	fds.read_file = open("/tmp/tmp", O_RDONLY);
	unlink("/tmp/tmp");
	return (fds);
}

void	save_heredoc_result(t_tree *tree, t_minishell *data)
{
	char			*line;
	t_io_file		fd;

	if (tree->token->fd_io.is_here_doc && tree->token->fd_io.is_expandable)
	{
		fd = get_tmp_file();
		if (fd.write_file == -1 || fd.read_file == -1)
			(perror("error:"), exit(1));
		line = get_next_line(0, &data->garb);
		while (line)
		{
			line = replace_exp(line, 0, *data, 1)[0];
			write(fd.write_file, line, ft_strlen(line));
			line = get_next_line(0, &data->garb);
		}
		if (dup_fd(0, fd.read_file) == -1)
			(ft_error("an error has occurs"), exit(1));
		close(fd.write_file);
	}
}

void	get_file_type(char *path, t_minishell *data)
{
	char	*error;
	int		type;

	type = path_type(path);
	if (path[ft_strlen(path) - 1] != '/')
		path = ft_strjoin(path, "/", &data->garb);
	if (type == -1)
	{
		error = ft_strjoin(path, NO_PATH, &data->garb);
		(ft_error(error), exit(127));
	}
	else if (type == IS_DIR)
	{
		error = ft_strjoin(path, IS_A_DIR, &data->garb);
		(ft_error(error), exit(126));
	}
	else
	{
		error = ft_strjoin(path, ":is not a directory", &data->garb);
		(ft_error(error), exit(126));
	}
}

void	run_command(t_tree *tree, t_minishell *data)
{
	char	*error;
	int		last_chr;

	if (execve(tree->token->str[0], tree->token->str,
			env_to_arr(&data->exp, &data->garb)) == -1)
	{
		(close(tree->pipe[0]), close(tree->pipe[1]));
		last_chr = ft_strlen(tree->token->str[0]);
		if (last_chr && tree->token->str[0][last_chr - 1] == '/')
		{
			get_file_type(tree->token->str[0], data);
			return ;
		}
		if (access(tree->token->str[0], X_OK))
		{
			error = ft_strjoin(NO_PERM, tree->token->str[0], &data->garb);
			(ft_error(error), exit(126));
		}
		error = ft_strjoin(CMD_ERROR, tree->token->str[0], &data->garb);
		(ft_error(error), exit(127));
	}
}

void	execute_command(t_tree *tree, int *status, t_minishell *data)
{
	int		pid;

	pid = fork();
	if (pid == -1)
	{
		perror("");
		return ;
	}
	if (pid == 0)
	{
		save_heredoc_result(tree, data);
		run_command(tree, data);
	}
	else
	{
		while (waitpid(pid, status, 0) != -1)
			;
		*status = get_command_signal(*status);
	}
}
