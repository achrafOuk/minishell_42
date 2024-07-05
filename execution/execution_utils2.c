/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 14:09:32 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/01 12:38:57 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	execute_command(t_tree *tree, int *status, t_env **env, t_gc **gc)
{
	char	*error;
	int		pid;

	pid = fork();
	if (pid == -1)
	{
		ft_error("fork failed: resource temporarily unavailable");
		return ;
	}
	if (pid == 0)
	{
		if (execve(tree->token->str[0], tree->token->str,
				env_to_arr(env, gc)) == -1)
		{
			(close(tree->pipe[0]), close(tree->pipe[1]));
			error = ft_strjoin("cannot find command:", tree->token->str[0], gc);
			(ft_error(error), exit(127));
		}
	}
	else
	{
		while (waitpid(pid, status, 0) != -1)
			;
		*status = get_command_signal(*status);
	}
}
