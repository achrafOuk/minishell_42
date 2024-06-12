/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   files_func.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/08 15:25:29 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/11 19:09:34 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_write_perm(char *file)
{
	struct stat	file_opt;

	if (access(file, F_OK) != 0)
		return (NOT_FOUND);
	stat(file, &file_opt);
	if (file_opt.st_mode < 32000)
		return (ft_error("Is a directory") ,IS_DIR);
	else
	{
		if (access(file, W_OK) == 0)
			return (OK_F);
		return (ft_error("permission denied"), NO_PERMISSIONS);
	}
}

int	check_read_perm(char *file)
{
	struct stat	file_opt;

	if (access(file, F_OK) != 0)
		return (ft_error("No such file or directory") ,NOT_FOUND);
	stat(file, &file_opt);
	if (access(file, R_OK) == 0)
		return (OK_F);
	else
		return (ft_error("permission denied"), NO_PERMISSIONS);
}

int	create_file(char *file_name)
{
	int	fd;
	int	stat;

	stat = check_write_perm(file_name);
	if (stat == IS_DIR)
		return (ft_error("is a directory\n"), -1);
	else if (stat == NO_PERMISSIONS)
		return (ft_error("permission denied"), -1);
	fd = open(file_name, O_TRUNC | O_CREAT | O_RDWR, 0644);
	if (fd < 0)
		return (ft_error("cannot create file"), -1);
	close(fd);
	return (0);
}

t_io_fd	open_files(t_redirection *out, t_redirection *in)
{
	t_io_fd	fd_io;

	if (out)
	{
		if (out->token == APPEND)
			fd_io.out = open(out->file_name, O_APPEND | O_CREAT | O_RDWR, 0644);
		else if (out->token == OUT_RID)
			fd_io.out = open(out->file_name, O_TRUNC | O_CREAT | O_RDWR, 0644);
	}
	else
		fd_io.out = 1;
	if (in)
	{
		if (in->token == HERE_DOC)
			fd_io.in = in->fd;
		else if (in->token == IN_RID)
			fd_io.in = open(in->file_name, O_RDWR, 0644);
	}
	else
		fd_io.in = 0;
	return (fd_io);
}

t_io_fd	get_io_files(t_redirection **rids)
{
	t_redirection	*last_out;
	t_redirection	*last_inp;
	t_redirection	*curr;
	t_io_fd			fd_io;

	fd_io.in = 0;
	fd_io.out = 1;
	last_inp = NULL;
	last_out = NULL;
	if (!rids || !*rids)
		return (fd_io);
	curr = *rids;
	while (curr)
	{
		if (curr->token == HERE_DOC || (curr->token == IN_RID
				&& check_read_perm(curr->file_name) > 0))
			last_inp = curr;
		else if (check_write_perm(curr->file_name) > -2
			&& ((curr->token == OUT_RID && !create_file(curr->file_name))
				|| curr->token == APPEND))
			last_out = curr;
		else
			return (fd_io);
		curr = curr->next;
	}
	fd_io = open_files(last_out, last_inp);
	return (fd_io);
}
