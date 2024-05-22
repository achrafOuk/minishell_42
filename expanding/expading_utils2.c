/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expading_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 19:09:29 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/22 17:30:16 by aoukouho         ###   ########.fr       */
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

char    *resplace_expading(t_exanding   *expading,char    *expression, int expandable)
{
    char    *result;
    char    *substr;
    char    *expand;
    int     start;
    int     end;
    int     i;

    result = NULL;
    i = 0;
    start = 0;
    end = 0;
    while(expression[i])
    {
        if (expression[i] == '$' && is_expandable(expression, i))
        {
            end = i - 1;
            substr = ft_substr(expression, start, end - start + 1);
            result = ft_strjoin(result, substr);
            end = find_end_of_expanding(expression, i + 1);
            expand = ft_substr(expression, i + 1, end - i);
            expand = replace_value(expand);
            result = ft_strjoin(result, expand);
            start = end + 1;
            end = -1;
        }
        i++;
    }
    substr = ft_substr(expression, start, i - 1 - start + 1);
    result = ft_strjoin(result, substr);
    return (result);
}
