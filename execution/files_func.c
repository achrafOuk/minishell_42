/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   files_func.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/08 15:25:29 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/23 15:20:58 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*detect_inavlid_red(char *file_name, t_gc **gc, t_minishell *data)
{
	t_exanding	ex;
	char		*file;

	init_expanding_data(&ex);
	if (count_expressions(file_name, *data, 1) != 1)
		return (0);
	else
	{
		file = get_exps(ex, file_name, 2, *data)[0];
		if (!is_contain('*', file) || expand_wild_cards_counter(file, ".") == 1)
			return (ft_strdup(file, gc));
	}
	return (0);
}

int	check_write_perm(char *file)
{
	struct stat	file_opt;

	if (!ft_strlen(file) || access(file, F_OK))
		return (NOT_FOUND);
	stat(file, &file_opt);
	if (S_ISDIR(file_opt.st_mode))
		return (IS_DIR);
	else
	{
		if (access(file, W_OK) == 0)
			return (OK_F);
		return (NO_PERMISSIONS);
	}
}

int	check_read_perm(char *file, int	*err, int type)
{
	struct stat	file_opt;

	*err = 0;
	if (type == HERE_DOC)
		return (1);
	if (access(file, F_OK) != 0)
		return (ft_error("No such file or directory"), *err = 1, NOT_FOUND);
	stat(file, &file_opt);
	if (access(file, R_OK) == 0)
		return (OK_F);
	else
		return (ft_error("permission denied"), *err = 1, NO_PERMISSIONS);
}

int	create_file(char *file_name, int *err, int type)
{
	int	fd;
	int	stat;

	*err = 0;
	stat = check_write_perm(file_name);
	if (stat == IS_DIR)
		return (ft_error("is a directory"), *err = 1, -1);
	else if (stat == NO_PERMISSIONS)
		return (ft_error("permission denied"), *err = 1, -1);
	if (type == OUT_RID && (stat == 1 || stat == -1))
	{
		fd = open(file_name, O_TRUNC | O_CREAT | O_RDWR, 0644);
		if (fd < 0)
			return (ft_error("cannot create file"), *err = 1, -1);
		close(fd);
	}
	else if (type == APPEND && stat == -1)
	{
		fd = open(file_name, O_CREAT | O_RDWR, 0644);
		if (fd < 0)
			return (ft_error("cannot create file"), *err = 1, -1);
		close(fd);
	}
	return (0);
}

t_io_fd	open_files(t_redirection *out, t_redirection *in, int err)
{
	t_io_fd	fd_io;

	fd_io.err = err;
	fd_io.out = 1;
	fd_io.in = 0;
	fd_io.is_here_doc = 0;
	if (out)
	{
		if (out->token == APPEND)
			fd_io.out = open(out->file_name, O_APPEND | O_CREAT | O_RDWR, 0644);
		else if (out->token == OUT_RID)
			fd_io.out = open(out->file_name, O_TRUNC | O_CREAT | O_RDWR, 0644);
	}
	if (in)
	{
		if (in->token == HERE_DOC)
		{
			fd_io.is_here_doc = 1;
			fd_io.is_expandable = !is_quote(in->file_name[0]);
			fd_io.in = in->fd;
		}
		else if (in->token == IN_RID)
			fd_io.in = open(in->file_name, O_RDONLY, 0644);
	}
	return (fd_io);
}
