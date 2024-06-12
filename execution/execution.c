/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 13:59:35 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/11 14:29:35 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void    create_pipe(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
{
    int pid;

    if (pipe(tree->pipe) == -1)
        (ft_error("cannot create pipe"), exit(130));
    pid = fork();
    if (pid == -1)
        (ft_error("cannot create pipe"), exit(130));
    if (pid == 0)
    {
        dprintf(2,"this is child\n");
        close(tree->pipe[0]);
        if (dup2(tree->pipe[1], 1) == -1)
            (ft_error("cannot dup files"), exit(130));
        close(tree->pipe[1]);
        execute_cmd(tree->left, tree, env, gc);
        exit(0);
    }
    else
    {
        dprintf(2,"this is parent\n");
        close(tree->pipe[1]);
        if (dup2(tree->pipe[0], 0) == -1)
            (ft_error("cannot dup files"), exit(130));
        close(tree->pipe[0]);
        execute_cmd(tree->right, tree, env, gc);
        while (waitpid(pid,NULL, 0) != -1)
            ;
    }
}

int	execute_single_cmd(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
{
    int status;
    int builtin_num;

    status = 0;
    tree->token = get_cmd(tree->token, env, gc);
    builtin_num = is_builtin(tree->token); 
    if (builtin_num)
	    status = execute_builin(builtin_num,tree->token, env, gc);
    else
	execute_command(tree, &status);
    return (status);
}

void    execute_cmd(t_tree *tree, t_tree *old_head, t_env **env, t_gc **gc)
{
    if (!tree)
        return ;
    if (tree->token->type == WORD)
    {
        execute_single_cmd(tree, old_head, env, gc);
        return ;
    }
    if (tree->token->type == PIPE)
        create_pipe(tree, tree, env, gc);
    close(tree->pipe[0]);
    close(tree->pipe[1]);
}

void    travel_tree(t_tree *tree, t_env **env, t_gc **gc)
{
    int stdin;
    int stdout;

    stdin = dup(0);
    stdout = dup(1);
    if (!tree)
        return ;
    execute_cmd(tree, NULL, env, gc);
    if (dup2(stdin, 0) == -1)
	    (ft_error("cannot dup files"), exit(130));
    close(stdin);
    if (dup2(stdout, 1) == -1)
	 (ft_error("cannot dup files"), exit(130));
    close(stdout);
}
