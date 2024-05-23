/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exanding.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 14:59:31 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 14:47:58 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANDING_H
# define EXPANDING_H

typedef struct s_exanding
{

char    *result;
char    *substr;
char    *expand;
int     start;
int     end;
int     i;
}   t_exanding;

char    *find_value(t_exanding *expanders, char    *name);
char    *resplace_expading(char    *expression, int isHereDoc);
char    *replace_value(char *expading);
void    init_expanding_data(t_exanding  *t_expand);
int 		is_valid_expander(char  expading);

#endif
