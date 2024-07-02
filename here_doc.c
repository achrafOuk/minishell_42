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

int	hd_open(char *del, int expand, t_gc **gc, t_env **env, t_minishell data)
{
	char	*input;
	int		write_fd;
	int		read_fd;
	char	*tmp;

	unlink("/tmp/here_doc");
	write_fd = open("/tmp/here_doc", O_CREAT | O_RDWR, 0777);
	read_fd = open("/tmp/here_doc", O_RDONLY);
	if (write_fd < 0 || read_fd < 0)
		return (ft_error("error encountered when opening here_docs"), -1);
	unlink("/tmp/here_doc");
	input = readline("heredoc> ");
	while (input && ft_strncmp(input, del))
	{
		tmp = input;
		if (!expand)
			input = replace_exp(input, 0, data, 1)[0];
		write(write_fd, input, ft_strlen(input));
		write(write_fd, "\n", 1);
		free(tmp);
		input = readline("heredoc> ");
	}
	close(write_fd);
	return (read_fd);
}

void	open_all_here_docs(t_cmd **cmds, t_gc **gc, t_env **exp, t_minishell data)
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
			while (redir)
			{
				if (redir->token == HERE_DOC)
					redir->fd = hd_open(remove_quotes(redir->file_name, gc),
						is_quote(redir->file_name[0]), gc, exp, data);
				redir = redir->next;
			}
		}
		c = c->next;
	}
}
