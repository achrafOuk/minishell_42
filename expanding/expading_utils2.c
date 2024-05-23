/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expading_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 19:09:29 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/23 14:47:48 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "exanding.h"

int is_end_of_expression(char   c)
{
    if (c == ' ')
        return (1);
    if (c == '\0')
        return (1);
    if (!ft_isdigit(c) && !ft_isalpha(c) && c != '_') 
        return (1);
    return (0);    
}

char    *clean_text(char    *expression)
{
    char    *result;
    if (expression && expression[0] == '"')
    {
        result = ft_substr(expression, 1, ft_strlen(expression) - 1);
        free(expression);
        return (result);
    }
    return (expression);
}

int find_end_of_expanding(char  *expression, int index)
{
    int i;

    i = index;
    if (expression[i] == '?' || ft_isdigit(expression[i]))
        return i;
    while (!is_end_of_expression(expression[i]))
        i++;
    return i - 1;
}

int is_expandable(char  *expression, int index)
{
    char    quate;
    int i;

    i = 0;
    quate = 0;
    while (i < index)
    {
        while (expression[i] != '\'' && expression[i] != '"' && i < index)
            i++;
       quate =  expression[i++];
       while (expression[i] != quate && i < index)
            i++;
        i++;
    }
    return (quate != '\'');
}

char    *resplace_expading(char    *expression, int isHereDoc)
{
    t_exanding  t_expand;

    init_expanding_data(&t_expand);
    while(expression[t_expand.i])
    {
        if (expression[t_expand.i] == '$' && is_valid_expander(expression[t_expand.i + 1]))
        {
            if (is_expandable(expression, t_expand.i) || isHereDoc)
            {
                t_expand.end = t_expand.i - 1;
                t_expand.substr = ft_substr(expression, t_expand.start, t_expand.end - t_expand.start + 1);
                t_expand.result = ft_strjoin(t_expand.result,t_expand.substr);
                t_expand.end = find_end_of_expanding(expression, t_expand.i + 1);
                t_expand.expand = ft_substr(expression, t_expand.i + 1, t_expand.end - t_expand.i);
                t_expand.expand = replace_value(t_expand.expand);
                t_expand.result = ft_strjoin(t_expand.result, t_expand.expand);
                t_expand.start =t_expand. end + 1;
                t_expand.end = -1;
            }
        }
        t_expand.i++;
    }
    t_expand.substr = ft_substr(expression,t_expand. start, t_expand.i - 1 - t_expand.start + 1);
    t_expand.result = ft_strjoin(t_expand.result,t_expand. substr);
    return (t_expand.result);
}
