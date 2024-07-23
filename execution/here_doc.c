/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 15:01:17 by aerrfig           #+#    #+#             */
/*   Updated: 2024/07/23 15:20:51 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	open_all_here_docs(t_cmd **cmds, t_gc **gc, t_minishell *data)
{
	t_cmd			*c;
	t_redirection	*redir;

	if (!cmds || !*cmds)
		return ;
	data->hd_int = 0;
	c = *cmds;
	while (c)
	{
		if (c->redirections)
		{
			redir = c->redirections;
			while (redir && !data->hd_int)
			{
				if (redir->token == HERE_DOC)
					redir->fd = hd_open(remove_quotes(redir->file_name, gc),
							data);
				redir = redir->next;
				data->is_herdoc_opend = 1;
			}
		}
		c = c->next;
	}
}
