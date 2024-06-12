/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 14:09:32 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/11 14:11:00 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void    execute_command(t_tree *tree, int *status)
{
    int pid;

    pid = fork();
    if (pid == -1)
        (ft_error("cannot create pipe"), exit(130));
    if (pid == 0)
    {
        if (execve(tree->token->str[0], tree->token->str, NULL) == -1)
        {
            close(tree->pipe[0]);
            close(tree->pipe[1]);
            (ft_error("cannot find command"), exit(127));
        }
    }
    else
    {
        close(tree->pipe[0]);
        close(tree->pipe[1]);
        while (waitpid(pid ,status, 0) != -1)
            ;
    }
}
