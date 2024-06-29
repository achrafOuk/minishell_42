
#include "../minishell.h"

int	get_quote_type(char *expression, int i)
{
	int quote_type;

	quote_type = 0;
	if (expression[i] == '\'')
		return (1);
	else if (expression[i] == '\"')
		return (2);
	return (0);
}

int	is_end_of_expression(char c)
{
	if (c == ' ')
		return (1);
	if (c == '\0')
		return (1);
	if (!ft_isdigit(c) && !ft_isalpha(c) && c != '_')
		return (1);
	return (0);
}

char	*clean_text(char *expression, t_gc **gc)
{
	char	*result;

	if (expression && expression[0] == '"')
	{
		result = ft_substr(expression, 1, ft_strlen(expression) - 1, gc);
		return (result);
	}
	return (expression);
}

int	find_end_of_expanding(char *expression, int index)
{
	int	i;

	if (!expression)
		return (0);
	i = index;
	if (expression[i] == '?' || ft_isdigit(expression[i]))
		return (i);
	while (!is_end_of_expression(expression[i]))
		i++;
	return (i - 1);
}

int	is_expandable(char *expression, int index)
{
	char	quate;
	int		i;

	i = 0;
	quate = 0;
	while (i < index)
	{
		while (expression[i] != '\'' && expression[i] != '"' && i < index)
			i++;
		quate = expression[i++];
		while (i < index && expression[i] != quate)
			i++;
		if (expression[i] == quate)
			quate = ' ';
		i++;
	}
	return (quate != '\'');
}
