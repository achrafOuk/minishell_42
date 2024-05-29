#ifndef TOKENIZER_H
# define TOKENIZER_H

# include "../minishell.h"

char	**js_split(char *str, char *sep, t_gc **gc);
int		count_tokens(char **str);
char	*double_this(char c, int *i, t_gc **gc);
int		check_double_token(char **str, int i);
char	**join_specials(char	**str, t_gc **gc);
int		is_contain(char c, char *str);
t_token	*get_last_node(t_token **head);
void	lst_add_back(t_token **head, t_token *new_node);
int		identify(char *str);
t_token	*create_token(char *str, int i, t_gc **gc);
t_token	*tokenize(char **str, t_gc **gc);
t_token	*get_tokens(char *prompt, t_gc **gc);

#endif