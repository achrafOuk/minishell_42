/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:34:38 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/18 15:43:41 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include <unistd.h>
# include <stdio.h>
# include <dirent.h>
# include <stdlib.h>

int	echo(char **input);
int	print_env(char **env);
int	pwd(void);
int	cd(char	*path);
#endif
