#include "../minishell.h"

#ifndef PARSER_H
# define PARSER_H

typedef struct	s_redirection
{
	char					*file_name;
	int						token;
	struct s_redirection	*next;
}	t_redirection;

typedef struct s_cmd
{
	char			**str;
	int				type;
	int				index;
	int				is_visited;
	t_redirection	*redirections;
	struct s_cmd	*next;
	struct s_cmd	*prev;
}	t_cmd;

t_cmd			*get_last_node_cmd(t_cmd **head);
void			lst_add_back_cmd(t_cmd **head, t_cmd *new_node);
t_cmd			*parse_tokens(t_token **tokens, t_gc **gc);
t_redirection	*get_last_node_red(t_redirection **head);
void			lst_add_back_red(t_redirection **head, t_redirection *new_node);

#endif