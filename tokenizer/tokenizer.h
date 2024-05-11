#ifndef TOKENIZER_H
# define TOKENIZER_H

# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include "../utils/minishell_utils.h"

enum e_types
{
	WORD = 0,
	ENV = 1,
	OUT_RID = 2,
	IN_RID = 3,
	HERE_DOC = 4,
	APPEND = 5,
	PIPE = 6,
	OR = 7,
	AND = 8,
	CLOSED_BRAC = 9,
	OPEN_BRAC = 10
};

typedef struct s_token
{
	char			*str;
	enum e_types	type;
	int				index;
	struct s_token	*next;
	struct s_token	*prev;
}	t_token;

char	**js_split(char *str, char *sep);
int		count_tokens(char **str);
char	*double_this(char c, int *i);
int		check_double_token(char **str, int i);
char	**join_specials(char	**str);
int		quotes_skip(char **str, int *indx, char *quote);
int		is_contain(char c, char *str);
char	*get_quoted_string(char **str, int *indx, char quote);


t_token	*get_last_node(t_token **head);
void	lst_add_back(t_token **head, t_token *new_node);
void	del_token(t_token *token);

int		identify(char *str);
t_token	*create_token(char *str, int i);
t_token	*tokenize(char **str);

t_token *get_tokens(char *prompt);

#endif