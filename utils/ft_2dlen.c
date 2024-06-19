#include "../minishell.h"

int	ft_2dlen(char **arr)
{
	int	i;
	int	c;

	i = 0;
	c = 0;
	if (!arr || !arr[0])
		return (0);
	while (arr[i])
	{
		c++;
		i++;
	}
	return (c);
}
