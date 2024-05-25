/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exanding.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aerrfig <aerrfig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/19 14:59:31 by aoukouho          #+#    #+#             */
/*   Updated: 2024/05/24 16:37:23 by aerrfig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXANDING_H
# define EXANDING_H

typedef struct s_exanding
{
	char	*result;
	char	*substr;
	char	*expand;
	int		start;
	int		end;
	int		i;

}	t_exanding;

# include "../minishell.h"

char	*find_value(t_exanding *expanders, char	*name);
char	*resplace_expading(char *exp, int isHereDoc, t_gc **gc, t_env **env);
char	*replace_value(char *expading);
void    init_expanding_data(t_exanding  *t_expand);
int		is_valid_expander(char *expading);

#endif
