/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expanders.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 18:03:55 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/19 19:02:51 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "exanding.h"

void    expand_expression(t_cmd *expander)
{
    while (expander)
    {
        expander = expander->next;
    }
}
