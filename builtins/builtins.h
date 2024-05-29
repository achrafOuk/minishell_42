/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:34:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/29 14:03:01 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include <unistd.h>
# include <stdio.h>
# include <dirent.h>
# include <stdlib.h>
# include "../minishell.h"

typedef struct s_num
{
	long long	num;
	int			is_flow;
}	t_num;

int	echo(char **input);
int	print_env(t_env **env);
int	pwd(void);
int	cd(char *path, t_env	**env, t_gc **gc);
void	ft_exit(char **input);
#endif
