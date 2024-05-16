/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/16 15:09:17 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/16 15:30:28 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int cd(char *path)
{
    char *pwd;

    pwd = path;
    if (!pwd)
    {
        pwd = getenv("HOME");
        if (!pwd)
        {
            printf("cd: HOME not set");
            return (1);
        }
    }
    if (chdir(pwd) == -1)
    {
        printf("cd: no such file or directory: %s",pwd);
        return (1);
    }
    return (0);
}