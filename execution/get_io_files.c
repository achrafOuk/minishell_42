/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_io_files.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/03 10:01:13 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/23 15:20:56 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_io_rids(t_io_fd *fd_io, t_redirection **inp, t_redirection **out)
{
	*fd_io = (t_io_fd){.in = 0, .out = 1, .err = 0,
		.is_expandable = 0, .is_here_doc = 0};
	*inp = NULL;
	*out = NULL;
}

t_io_fd	get_io_files(t_redirection **rids, t_gc **gc, t_minishell *data)
{
	t_redirection	*last_out;
	t_redirection	*last_inp;
	t_redirection	*curr;
	t_io_fd			fd_io;

	init_io_rids(&fd_io, &last_inp, &last_out);
	if (!rids || !*rids)
		return (fd_io);
	curr = *rids;
	while (curr)
	{
		curr->file_name = detect_inavlid_red(curr->file_name, gc, data);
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
	return (open_files(last_out, last_inp, fd_io.err));
}
