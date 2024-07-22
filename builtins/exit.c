/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/04 10:10:50 by aoukouho          #+#    #+#             */
/*   Updated: 2024/07/04 10:55:18 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_nbr(char *str, int i, int nbr_count)
{
	while (str[i])
	{
		if (ft_isdigit(str[i]))
		{
			nbr_count++;
			while (ft_isdigit(str[i + 1]))
				i++;
		}
		i++;
	}
	return (nbr_count);
}

int	skip_space(char *str, int i)
{
	while (str[i] && is_space(str[i]))
		i++;
	if (str[i] == '-' || str[i] == '+')
		i++;
	return (i);
}

int	is_valid_string(char *str)
{
	int	signs;
	int	i;
	int	len;
	int	nbr_count;

	signs = 0;
	i = 0;
	len = 0;
	nbr_count = 0;
	if (!str)
		return (1);
	if (str[0] == '\0' && !str[1])
		return (1);
	i = skip_space(str, i);
	nbr_count = count_nbr(str, i, nbr_count);
	while (str[i])
	{
		if (!ft_isdigit(str[i]) && !is_space(str[i]))
			return (0);
		(1) && (len++, i++);
	}
	if (signs > 1 || len == 0 || nbr_count != 1)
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

void	ft_exit(char **input, int status)
{
	t_num			result;
	unsigned char	exit_input;

	if (!input[0])
		exit(status);
	if (is_valid_string(input[0]) && input[1] != NULL)
	{
		ft_error("exit: too many arguments");
		return ;
	}
	result = ft_atoi(*input);
	if (!is_valid_string(*input) || result.is_flow)
	{
		ft_error("numeric argument required");
		rl_clear_history();
		exit(255);
	}
	exit_input = (unsigned char)result.num;
	rl_clear_history();
	exit(exit_input);
}
