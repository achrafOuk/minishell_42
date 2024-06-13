/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:59:35 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/13 13:09:07 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int   	create_pipe(t_tree *tree, t_env **env, t_gc **gc)
{
    int pid[2];
    int status;

    if (pipe(tree->pipe) == -1)
    {
	ft_error("cannot create pipe");
	return (1);
    }
    pid[0] = fork();
    if (pid[0] == -1)
    {
	ft_error("fork failed: resource temporarily unavailable");
	return (1);
    }
    if (pid[0] == 0)
    {
        close(tree->pipe[0]);
        if (dup2(tree->pipe[1], 1) == -1)
            (ft_error("cannot dup files"), exit(1));
        close(tree->pipe[1]);
        status = execute_cmd(tree->left, env, gc);
	exit(status);
    }
	pid[1] = fork();
	if (pid[1] == -1)
		(ft_error("fork failed: resource temporarily unavailable") ,(close(tree->pipe[0]), close(tree->pipe[1])), exit(1));
	if (pid[1] == 0)
	{
		close(tree->pipe[1]);
		if (dup2(tree->pipe[0], 0) == -1)
		    (ft_error("cannot dup files"), exit(1));
		close(tree->pipe[0]);
		status = execute_cmd(tree->right, env, gc);
		exit(status);
	}
	(close(tree->pipe[0]), close(tree->pipe[1]));
        waitpid(pid[0], NULL, 0);
	waitpid(pid[1], &status, 0);
	if (!WIFEXITED(status))
		status = 1;
	else 
		status = WEXITSTATUS(status);
    return (status);
}

int	execute_single_cmd(t_tree *tree, t_env **env, t_gc **gc)
{
    int status;
    int builtin_num;

    status = 0;
    tree->token = get_cmd(tree->token, env, gc);
    tree->token->fd_io = get_io_files(&tree->token->redirections);
    dup_fd(0,tree->token->fd_io.in);
    dup_fd(1,tree->token->fd_io.out);
    builtin_num = is_builtin(tree->token); 
    if (builtin_num)
	    status = execute_builin(builtin_num,tree->token, env, gc);
    else
	execute_command(tree, &status);
    return (status);
}

int	execute_cmd(t_tree *tree, t_env **env, t_gc **gc)
{
	int status;

    status = 0;
    if (!tree)
        return (0);
    if (tree->token->type == WORD && tree->token->str && ft_strlen(tree->token->str[0]))
    {
        status = execute_single_cmd(tree, env, gc);
        return (status);
    }
    if (tree->token->type == PIPE)
        status = create_pipe(tree, env, gc);
    
    if (tree->token->type == WORD)
        printf("%d-%s\n", status, tree->token->str[0]);
            
    if (tree->token->type == AND || tree->token->type == OR)
    {
		status = execute_cmd(tree->left, env, gc);
        if (tree->left->token->type == WORD)
            printf("%d-%s\n", status, tree->left->token->str[0]);
		if ((tree->token->type == AND  && status == 0)
            || (tree->token->type == OR  && status != 0))
			status = execute_cmd(tree->right, env, gc);
    }
    close(tree->pipe[0]);
    close(tree->pipe[1]);
    return (status);
}

void    travel_tree(t_tree *tree, t_env **env, t_gc **gc)
{
    int stdin;
    int stdout;

    stdin = dup(0);
    stdout = dup(1);
    if (!tree)
        return ;
    execute_cmd(tree, env, gc);
    if (dup2(stdin, 0) == -1)
	    (ft_error("cannot dup files"), exit(130));
    close(stdin);
    if (dup2(stdout, 1) == -1)
	 (ft_error("cannot dup files"), exit(130));
    close(stdout);
}
