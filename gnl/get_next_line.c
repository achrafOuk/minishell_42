/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/05 11:47:14 by aerrfig           #+#    #+#             */
/*   Updated: 2024/06/12 15:17:20 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_read(int fd, char *str, t_gc **gc)
{
	char	*buff;
	int		readed;

	buff = su_malloc((size_t)BUFFER_SIZE + 1, gc);
	if (!buff)
		return (free(str), str = NULL, NULL);
	readed = 1;
	while (!ft_strchr(str, '\n') && readed != 0)
	{
		readed = read(fd, buff, BUFFER_SIZE);
		buff[readed] = '\0';
		if (readed == -1)
			return (free(buff), NULL);
		str = ft_strjoin(str, buff, gc);
	}
	if (!str || !*str)
		return (free(str), str = NULL, NULL);
	return (str);
}

char	*_get_line(char *line, t_gc **gc)
{
	char	*res;
	int		i;

	i = 0;
	if (!line || !*line)
		return (free(line), line = NULL, NULL);
	while (line[i] && line[i] != '\n')
		i++;
	if (!ft_strchr(line, '\n'))
		i--;
	res = su_malloc(i + 2, gc);
	i = 0;
	while (line[i] && line[i] != '\n')
	{
		res[i] = line[i];
		i++;
	}
	if (line[i] == '\n')
		res[i++] = '\n';
	res[i] = 0;
	return (res);
}

char	*get_rem(char *line, t_gc **gc)
{
	char	*res;
	int		i;
	int		j;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (!line[i])
		return (NULL);
	res = su_malloc(ft_strlen(line) - i, gc);
	if (!res)
		return ( NULL);
	j = 0;
	i++;
	while (line[i + j])
	{
		res[j] = line[i + j];
		j++;
	}
	res[j] = 0;
	return (res);
}

char	*get_next_line(int fd, t_gc **gc)
{
	char		*line;
	static char	*rem_str = NULL;

	line = 0;
	if (BUFFER_SIZE <= 0
		|| read(fd, 0, 0) == -1 || BUFFER_SIZE > 2147483647)
		return (free(rem_str), rem_str = NULL, NULL);
	rem_str = ft_read(fd, rem_str, gc);
	if (!rem_str)
		return (NULL);
	line = _get_line(rem_str, gc);
	if (!line)
		return (free (rem_str), rem_str = NULL, NULL);
	rem_str = get_rem(rem_str, gc);
	return (line);
}
