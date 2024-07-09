/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/22 15:05:20 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

#include "../minishell.h"

void    setpath(char *key, char *value, t_env **env, t_gc **gc)
{
    char *path;
    char **result;

    path = ft_strjoin(key, value, gc);
    result = ft_split(path, "", gc);
    export_func(env, result, gc);
}

int    cd(char *path, t_env **env, t_gc **gc)
{
    char        *current_dir;
    char        *new_dir;
    int    exit_status;
    static char    *oldpwd;

    exit_status = 0;
    current_dir = getcwd(NULL, 0);
    if (path == NULL)
        path = find_env_val(env, "HOME", gc);
    if (current_dir == NULL)
    {
        perror("");
        current_dir = oldpwd;
    }
    setpath("OLDPWD=", current_dir, env, gc);
    if (!ft_strcmp(path, ".."))
	    path = ft_strjoin(path, "/..", gc);
    if (!ft_strcmp(path, "."))
	    path = ft_strjoin(path, "/.", gc);
    if (chdir(path) != 0)
    {
        perror("");
        exit_status = 1;
    }
    new_dir = getcwd(NULL, 0);
    if (!new_dir)
    {
        perror("");
        new_dir = ft_strjoin(current_dir, "/..", gc);
        exit_status = 1;
    }
    setpath("PWD=", new_dir, env, gc);
    oldpwd = new_dir;
    return (0);
}
