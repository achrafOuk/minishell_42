/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 15:05:55 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/13 09:20:52 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_builtin(t_cmd	*cmd)
{
	char	*builtins[8];
	int		i;

	if (!cmd->str)
		return (0);
	builtins[0] = "echo";
	builtins[1] = "cd";
	builtins[2] = "env";
	builtins[3] = "exit";
	builtins[4] = "pwd";
	builtins[5] = "export";
	builtins[6] = "unset";
	builtins[7] = NULL;
	i = -1;
	while (++i < 7)
	{
		if (!ft_strcmp(cmd->str[0], builtins[i]))
			return (i + 1);
	}
	return (0);
}

t_cmd	*get_cmd_path(t_cmd	*cmd, t_env **env, t_gc **gc)
{
	char	*path;
	int		i;
	char	*cmd_path;
	char	**paths;

	if ((cmd->str && !ft_strlen(cmd->str[0])) || !cmd->str)
		return (cmd);
	path = find_env_val(env, "PATH", gc);
	if (path == NULL)
		return (cmd);
	paths = ft_split(path, ":", gc);
	i = -1;
	while (paths && paths[++i])
	{
		cmd_path = ft_strjoin(paths[i], "/", gc);
		if (!cmd_path)
			return (NULL);
		cmd_path = ft_strjoin(cmd_path, cmd->str[0], gc);
		if (!cmd_path)
			return (NULL);
		if (access(cmd_path, X_OK) == 0)
			return (cmd->str[0] = cmd_path, cmd);
	}
	return (cmd);
}

t_cmd	*get_cmd(t_cmd	*cmd, t_env **env, t_gc **gc)
{
	if (cmd == NULL)
		return (cmd);
	if (cmd->type != WORD || is_builtin(cmd))
		return (cmd);
	else if (cmd->str && cmd->str[0]
		&& (cmd->str[0][0] == '.' || cmd->str[0][0] == '/'))
		return (cmd);
	cmd = get_cmd_path(cmd, env, gc);
	return (cmd);
}

int	execute_builin(int builtin, t_cmd *cmd, t_minishell *data)
{
	int	status;

	if (builtin == ECHOO)
		status = echo(cmd->str + 1);
	if (builtin == CD)
		status = cd(cmd->str[1], data);
	if (builtin == EXIT)
		ft_exit(cmd->str + 1, data->status);
	if (builtin == PWD)
		status = pwd(&(data)->exp, &(data)->garb);
	if (builtin == EXPORT)
		status = export_func(&(data)->exp, cmd->str + 1, &(data)->garb);
	if (builtin == UNSET)
		status = unset(&(data)->exp, cmd->str + 1);
	if (builtin == ENV)
		print_env(&(data)->exp);
	return (status);
}
