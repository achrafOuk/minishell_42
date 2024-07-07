/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 15:01:17 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/02 12:13:39 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	open_all_here_docs(t_cmd **cmds, t_gc **gc, t_minishell *data)
{
	t_cmd			*c;
	t_redirection	*redir;

	if (!cmds || !*cmds)
		return ;
	c = *cmds;
	while (c)
	{
		if (c->redirections)
		{
			redir = c->redirections;
			while (redir && !data->status)
			{
				if (redir->token == HERE_DOC)
					redir->fd = hd_open(remove_quotes(redir->file_name, gc), is_quote(redir->file_name[0]), data);
				redir = redir->next;
			}
		}
		c = c->next;
	}
}
