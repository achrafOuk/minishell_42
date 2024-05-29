#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "dirent.h"
#include "sys/stat.h"
#include "utils/minishell_utils.h"

int	check_se_wild(char *wild, char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (!str || !wild)
		return (1);
	while (str[i] && wild[i] && (wild[i] != '*') && (wild[i] == str[i]))
		i++;
	if (wild[i] && wild[i] != '*')
		return (0);
	i = ft_strlen(wild) - 1;
	j = ft_strlen(str) - 1;
	while (str[j] && wild[i] && (wild[i] != '*') && (wild[i] == str[j]))
	{
		i--;
		j--;
	}
	if (wild[i] && wild[i] != '*')
		return (0);
	return (1);
}

int	count_char(char *wild)
{
	int	c;
	int	i;

	c = 0;
	i = 0;
	while (wild[i])
	{
		c += (wild[i] != '*');
		i++;
	}
	return (c);
}

int	find_wild(char *wild, char *str)
{
	int	i;
	int	j;
	int	c;
	int	t;

	i = 0;
	j = 0;
	c = 0;
	t = 0;
	while (str && wild[i])
	{
		i += (wild[i] == '*');
		if (wild[i] && wild[i] != '*')
		{
			t = 0;
			while (str[j] && str[j] != wild[i])
				j++;
			while (wild[i] && (wild[i] != '*') && str[j] && (wild[i] == str[j]))
				t += (i++ + j++) * 0 + 1;
			c += ((!wild[i]) || wild[i] == '*') * t;
			if (wild[i])
				i++;
		}
	}
	return ((c == count_char(wild)) * (check_se_wild(wild, str)));
}

int main()
{
	DIR 			*d;
	struct dirent	*files;

	d = opendir(".");
	char *s  = ft_strdup("****", 0);
	if (d)
	{
		while ((files = readdir(d)) != NULL)
		{
			if (find_wild(s, files->d_name) && (ft_strncmp(files->d_name, ".") && ft_strncmp(files->d_name, "..")))
				printf("%s\n", files->d_name);
		}
		closedir(d);
	}
	return (0);
}
