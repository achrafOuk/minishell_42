/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanders_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/23 15:18:14 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 18:18:33 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "exanding.h"

char    *replace_value(char *expading)
{
    return "random_value";
}

void    init_expanding_data(t_exanding  *t_expand)
{
    t_expand->result = NULL;
    t_expand->i = 0;
    t_expand->start = 0;
    t_expand->end = 0;
}

int is_valid_expander(char  *expading)
{
    int result;

    result = 0;
    if (!expading)
        return (result);
    if (expading[0] == '$')
        result = 1;
    return  (result && (expading[1] == '?' || ft_isdigit(expading[1]) || ft_isalpha(expading[1])));
}
