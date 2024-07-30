/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 14:09:32 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/11 11:24:22 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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

int	is_a_file(char *file)
{
	struct stat	file_opt;

	if (!ft_strlen(file) || access(file, F_OK))
		return (NOT_FOUND);
	stat(file, &file_opt);
	if (S_ISDIR(file_opt.st_mode))
		return (IS_DIR);
	return (0);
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
		if (tree->token->str[0][last_chr - 1] == '/')
		{
			if (is_a_file(tree->token->str[0]) == -1)
			{
				error = ft_strjoin(tree->token->str[0], ": No such file or directory", &data->garb);
				(ft_error(error), exit(127));
			}
			else if (is_a_file(tree->token->str[0]) == IS_DIR)
			{
				error = ft_strjoin(tree->token->str[0], ": Is a directory", &data->garb);
				(ft_error(error), exit(126));
			}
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
