/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/27 14:12:44 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	setpath(char *key, char *value, t_env **env, t_gc **gc)
{
	char	*path;
	char	**result;

	path = ft_strjoin(key, value, gc);
	result = ft_split(path, "", gc);
	export_func(env, result, gc);
}

char *get_path(char *current_dir, t_minishell *data, char *path)
{
    char *new_dir;

    new_dir = getcwd(NULL, 0);
    if (!new_dir)
    {
        new_dir = ft_strjoin(current_dir, "/", &(data)->garb);
        new_dir = ft_strjoin(new_dir, path, &(data)->garb);
    }
    else
    {
        char *temp = new_dir;
        new_dir = ft_strdup(new_dir, &(data)->garb);
        free(temp);
    }
    return (new_dir);
}

char	*get_current_path(t_minishell *data, int *exit_status)
{
	char	*current_dir;

	current_dir = getcwd(NULL, 0);
	if (!current_dir)
	{
		current_dir = data->tmp_path;
		perror(NULL);
		*exit_status = 1;
	}
	else
		data->tmp_path = current_dir;
	return (current_dir);
}

int	cd(char *path, t_minishell *data)
{
	char	*current_dir;
	char	*new_dir;
	char	*tmp;
	int		exit_status;

	exit_status = 0;
	current_dir = get_current_path(data, &exit_status);
	if (!path)
		path = find_env_val(&(data)->exp, "HOME", &(data)->garb);
	if (chdir(path) == 0)
	{
		new_dir = get_path(current_dir, data, path);
		data->tmp_path = current_dir;
	}
	else
	{
		(perror("cd"), exit_status = 1);
		new_dir = current_dir;
	}
	setpath("OLDPWD=", current_dir, &(data)->exp, &(data)->garb);
	setpath("PWD=", new_dir, &(data)->exp, &(data)->garb);
	tmp = data->tmp_path;
	data->tmp_path = new_dir;
	free(tmp);
	return (exit_status);
}
