

#include "../minishell.h"

char	*get_expand_expression(char *str, int start, t_gc **gc)
{
	int end;

	start++;
	end = start;
	while (str[end] && !is_end_of_expression(str[end]))
		end++;
	return (ft_substr(str,start, end - start, gc));
}

int	is_valid_expander(char *expading)
{
	int	result;

	result = 0;
	if (!expading)
		return (result);
	if (expading[0] == '$')
		result = 1;
	return (result && (expading[1] == '?'
			|| ft_isdigit(expading[1]) || ft_isalpha(expading[1])));
}
