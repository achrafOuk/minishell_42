/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/29 15:05:55 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/30 14:45:25 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../utils/minishell_utils.h"

int	is_builtin(t_cmd	*cmd)
{
	char *builtins[8];
	int	i;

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
		if (!ft_strcmp(cmd->str[0],builtins[i]))
			return (1);
	}
	return (0);
}

t_cmd	*get_cmd_path(t_cmd	*cmd, t_env **env, t_gc **gc)
{
	char	*path;
	int	i;
	char	*cmd_path;
	char	**paths;

	if (cmd->str && !ft_strlen(cmd->str[0]))
		return (cmd);
	path = find_env_val(env, "PATH", gc);
	paths = ft_split(path,':', gc);
	i = -1;
	while (paths[++i])
	{
		cmd_path = ft_strjoin(paths[i], "/", gc);
		if (!cmd_path)
			return (NULL);
		cmd_path = ft_strjoin(cmd_path , cmd->str[0], gc);
		if (!cmd_path)
			return (NULL);
		if (access(cmd_path, X_OK) == 0)
		{
			cmd->str[0] = cmd_path;
			return (cmd);
		}
	}
	return (cmd);
}

t_cmd	*get_cmd(t_cmd	*cmd, t_env **env, t_gc **gc)
{
	if (cmd == NULL)
		return (cmd);
	if (cmd->type != 0 || is_builtin(cmd))
		return (cmd);
	else if (cmd->str && (cmd->str[0][0] == '.' || cmd->str[0][0] == '/'))
		return (cmd);
	cmd = get_cmd_path(cmd, env, gc);
	return (cmd);
}

