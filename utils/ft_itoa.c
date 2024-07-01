/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/04 16:40:56 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/01 11:54:25 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	ft_count_digits(int n)
{
	int	count_digits;

	count_digits = 0;
	while (n != 0)
	{
		n = n / 10;
		count_digits++;
	}
	return (count_digits);
}

static char	*ft_get_number_char(char *number, long int kn, int i)
{
	while (kn != 0)
	{
		number[i--] = (kn % 10) + 48;
		kn = kn / 10;
	}
	return (number);
}

char	*ft_itoa(int n, t_gc **gc)
{
	int				digits_counter;
	int				result_counter;
	char			*number;
	long int		ln;

	ln = n;
	digits_counter = ft_count_digits(n);
	result_counter = digits_counter;
	if (ln == 0)
		return (ft_strdup("0", gc));
	if (ln < 0)
		result_counter++;
	number = su_malloc(result_counter + 1, gc);
	if (!number)
		return (NULL);
	if (ln < 0)
	{
		number[0] = '-';
		ln = ln * -1;
	}
	number = ft_get_number_char(number, ln, result_counter - 1);
	number[result_counter] = '\0';
	return (number);
}
