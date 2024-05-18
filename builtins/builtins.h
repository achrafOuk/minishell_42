/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:34:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 18:54:07 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include <unistd.h>
# include <stdio.h>
# include <dirent.h>
# include <stdlib.h>

typedef struct s_num
{
	unsigned long long	num;
	int			is_flow;
}	t_num;

int	echo(char **input);
int	print_env(char **env);
int	pwd(void);
int	cd(char	*path);
#endif
