/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/25 15:06:32 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/25 21:26:23 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int is_quote(char   c)
{
    return (c == '"' || c == '\'');
}

void    flag_range(int *arr,int len, int start, int end)
{
    int i;

    i = start + 1;
    while(i < len && i < end)
    {
        arr[i] = 1;
        i++;
    }
}

int *is_inside_quote(char    *input, t_gc **gc, int len)
{
    int     i;
    int     start;
    int     end;
    char    quote;
    int     *flags;

    i = 0;
    start = 0;
    end = 0;
    quote = ' ';
    flags = ft_calloc(len, sizeof(int), gc);
    while (flags && input[i])
    {
        start = i;
        while (input[start] && !is_quote(input[start]))
            start++;
        if (input[start] != '\0')
        {
            end = start + 1;
            quote = input[start];
            while (input[end] && input[end] != quote)
                end++;
            i = end;
            flag_range(flags ,len, start, end);
        }
        i++;
    }
    return (flags);
}

int	count_reminders(char	*input, int	*arr)
{
	int	result;
	int	i;

	result = 0;
	i = 0;
	if (!input || !arr)
		return (result);
	while (input[i])
	{
		if (is_quote(input[i]) && arr[i] == 1)
			result++;
		i++;
	}
	return (result);
}

void	fill_result(char	*result,char	*input, int	*arr)
{
	int	i;
	int	j;

	if (!result || !input || !arr)
		return ;
	i = 0;
	j = 0;
	while (input[i])
	{
		if (!(is_quote(input[i]) && arr[i] == 0))
		{
			result[j++] = input[i];
		}
		i++;
	}
}

char	*remove_quotes(char	*str,t_gc **gc)
{
	int		*flags;
	char	*result;
	int		count_elm;
	int		str_len;

	result = NULL;
	if (!str)
		return (result);
	str_len = ft_strlen(str);
	flags = is_inside_quote(str, gc, ft_strlen(str));
	count_elm =	count_reminders(str, flags);
	result = ft_calloc(str_len - count_elm + 1, sizeof(str), gc);
	fill_result(result, str, flags);
	return (result);
}
