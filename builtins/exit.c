/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 18:31:16 by aoukouho          #+#    #+#             */
/*   Updated: 2024/06/12 16:14:13 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_space(char c)
{
	return (('\t' <= c && c <= '\r') || c == ' ');
}

int	is_valid_string(char *str)
{
	int	signs;
	int	i;
	int	len;

	signs = 0;
	i = 0;
	len = 0;
	if (!str)
		return (1);
	if (str[0] == '0' && !str[1])
		return (1);
	while (is_space(str[i]))
		i++;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		len++;
		i++;
	}
	if (signs > 1 || len == 0)
		return (0);
	return (1);
}

t_num	ft_atoi(const char *str)
{
	int		i;
	t_num	res;
	int		sign;

	sign = 1;
	i = 0;
	res.num = 0;
	res.is_flow = 0;
	while (is_space(str[i]))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i++] == '-')
			sign = -1;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res.num *= 10;
		res.num += str[i] - '0';
		if (res.num > 9223372036854775807 || res.num - 2 < -9223372036854775807)
			res.is_flow = 1;
		i++;
	}
	return ((t_num){res.num * sign, res.is_flow});
}

void	ft_exit(char **input)
{
	t_num			result;
	unsigned char	exit_input;

	if (!input[0])
		exit(0);
	if (input[1] != NULL)
	{
		ft_error("exit: too many arguments");
		return ;
	}
	result = ft_atoi(*input);
	if (!is_valid_string(*input) || result.is_flow)
	{
		ft_error("numeric argument required");
		exit(255);
	}
	exit_input = (unsigned char)result.num;
	exit(exit_input);
}
