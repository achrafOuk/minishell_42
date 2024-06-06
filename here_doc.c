/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/06 15:01:17 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/06 19:30:56 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int hd_open(char *del, int expand, t_gc **gc, t_env **env)
{
	char	*input;
	int		write_fd;
	int		read_fd;
	char	*tmp;

	unlink("/tmp/here_doc");
	write_fd = open("/tmp/here_doc", O_CREAT | O_RDWR, 0777);
	read_fd = open("/tmp/here_doc", O_RDONLY, 0777);
	unlink("/tmp/here_doc");
	input = readline("heredoc> ");
	while (input && ft_strncmp(input, del))
	{
		tmp = input;
		if (!expand)
			input = resplace_expading(input, 1, gc, env);
		write(write_fd, input, ft_strlen(input));
		write(write_fd, "\n", 1);
		free(tmp);
		input = readline("heredoc> ");
	}
	return (read_fd);
}

int main(int ac, char **av, char **env)
{
	t_gc	*garb;
	t_env	*exp;
	char	buff[255];
	char	*del = "\'ok\'";

	garb = NULL;
	exp = dup_env(env, &garb);
	int fd = hd_open(remove_quotes(del, &garb),
		is_contain('\"', del) || is_contain('\'', del), &garb, &exp);
	read(fd, buff, 255);
	printf("%s", buff);
}
