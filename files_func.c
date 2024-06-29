/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   files_func.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/08 15:25:29 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/22 15:08:11 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*detect_inavlid_red(char *file_name, t_gc **gc, t_env **exp)
{
	char	*file;
	int		i;
	int		words;

	i = -1;
	words = 0;
	if (!file_name)
		return (0);
	/* file = resplace_expading(file_name, 0, gc, exp); */
	return (file);
	/* if (is_quoted(file)) */
	/* 	return (remove_quotes(file, gc)); */
	/* file = remove_quotes(file, gc); */
	i = 0;
	while (file && file[i])
	{
		while (file[i] && (file[i] == ' ' || file[i] == '\t'))
			i++;
		if (file[i])
			words++;
		while (file[i] && file[i] != ' ' && file[i] != '\t')
			i++;
	}
	if (words != 1)
		return (0);
	return (file);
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
			fd_io.in = open(in->file_name, O_RDONLY, 0644);
	}
	else
		fd_io.in = 0;
	return (fd_io);
}

t_io_fd	get_io_files(t_redirection **rids, t_gc **gc, t_env **exp)
{
	t_redirection	*last_out;
	t_redirection	*last_inp;
	t_redirection	*curr;
	t_io_fd			fd_io;

	fd_io = (t_io_fd){.in = 0, .out = 1, .err = 0};
	last_inp = NULL;
	last_out = NULL;
	if (!rids || !*rids)
		return (fd_io);
	curr = *rids;
	while (curr)
	{
		curr->file_name = detect_inavlid_red(curr->file_name, gc, exp);
		if (!curr->file_name && curr->token != HERE_DOC)
			return (ft_error("ambigious redirect"), fd_io.err = 1, fd_io);
		if ((curr->token == HERE_DOC || curr->token == IN_RID)
			&& check_read_perm(curr->file_name, &fd_io.err, curr->token) > 0)
			last_inp = curr;
		else if ((curr->token == APPEND || curr->token == OUT_RID)
			&& create_file(curr->file_name, &fd_io.err, curr->token) >= 0)
			last_out = curr;
		else
			return (fd_io);
		curr = curr->next;
	}
	fd_io = open_files(last_out, last_inp, fd_io.err);
	return (fd_io);
}
