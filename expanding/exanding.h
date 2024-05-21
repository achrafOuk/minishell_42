/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exanding.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 14:59:31 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/21 19:04:02 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANDING_H
# define EXPANDING_H

typedef struct s_exanding
{
    char    *name;
    char    *value;
    struct s_exanding   *next;
}   t_exanding;

char    *find_value(t_exanding *expanders, char    *name);
char    *resplace_expading(t_exanding   *expading,char    *expression, int expandable);
char    *replace_value(char *expading);
#endif
