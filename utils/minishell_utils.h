/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell_utils.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 16:02:31 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/21 16:40:11 by aoukouho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_UTILS_H
# define MINISHELL_UTILS_H
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>

int		is_between(int num1, int num2, int min, int max);
int		ft_strncmp(const char *s1, const char *s2);
int		ft_strcmp(const char *s1, const char *s2);
char	*ft_strjoin(char *s1, char *s2);
int		check_double_token(char **str, int i);
char	*ft_strdup(char *s);
int		ft_strlen(char *s);
int		is_contain(char c, char *str);
char	*ft_strstr(char *str, char *to_find);
void	ft_error(char *msg);
int		is_inside_q(char *str, int i);
char	*ft_substr(char *s, unsigned int start, size_t len);
int		ft_isdigit(int c);
int		ft_isalpha(int c);

#endif
