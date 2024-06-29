#include "../minishell.h"

void	init_expanding_data(t_exanding *t_expand)
{
	t_expand->result = NULL;
	t_expand->f_res = NULL;
	t_expand->i = 0;
	t_expand->start = 0;
	t_expand->end = 0;
}

char    **resplace_expading(char *exp, int split, t_gc **gc, t_env **env, int expandit)
{
    t_exanding    val;
    int            can_expandit;

    init_expanding_data(&val);
    while (exp[val.i])
    {
        can_expandit = is_valid_expander(exp + val.i);
        if (can_expandit && is_expandable(exp, val.i) && expandit)
        {
            val.end = val.i - 1;
            val.substr = ft_substr(exp, val.start, val.end - val.start + 1, gc);
            val.f_res = ft_strjoin(val.f_res, val.substr, gc);
            val.end = find_end_of_expanding(exp, val.i + 1);
            val.expand = ft_substr(exp, val.i + 1, val.end - val.i, gc);
	    val.expand = find_env_val(env, val.expand, gc);
	    /* if (!val.expand) */
		    /* val.expand = ft_strdup("", gc); */
            val.f_res = ft_strjoin(val.f_res, val.expand, gc);
            val.start = val.end + 1;
            val.end = -1;
        }
        val.i++;
    }
    val.substr = ft_substr(exp, val.start, val.i - val.start, gc);
    val.f_res = ft_strjoin(val.f_res, val.substr, gc);
    if (split)
        val.result = ft_split(val.f_res, ' ', gc);
    else
    {
        val.result = su_malloc((sizeof(char *) * 2), gc);
        val.result[0] = ft_strdup(val.f_res, gc);
        val.result[1] = NULL;
    }
    return (val.result);
}

int	count_expressions(char *exp,  t_gc **gc, t_env **env)
{
    int isQuoted;
    int counter;
    int end;
    int start;
    char **result;
    t_exanding    val;

    val.i = 0;
    start = 0;
    end = 0;
    counter = (get_quote_type(exp, val.i) != 0);
    while(exp[val.i]) 
    {
	    isQuoted = get_quote_type(exp, val.i);
	    start = val.i;
	    end = val.i + 1;
	    if (exp[start] && isQuoted)
	    {
		    start++;
		    end = start;
		    while (exp[end] && isQuoted != get_quote_type(exp, end))
			    end++;
	    }
	    else if (exp[start] && !isQuoted)
	    {
		    end = val.i + 1;
		    while (exp[end] && isQuoted == get_quote_type(exp, end))
			    end++;
	    }
	    val.substr = ft_substr(exp, start,end - start, gc);
	    result = resplace_expading(val.substr, !isQuoted, gc, env, isQuoted!=1);
	    if (!isQuoted && ft_2dlen(result))
		    counter += ft_2dlen(result) - (val.i != 0);
	    else if (isQuoted && !counter)
		    counter += 1;
	    val.i = end + (get_quote_type(exp, val.i) != 0);
    }
    return (counter);
}

char	**expandit(char *exp,  t_gc **gc, t_env **env)
{
	char	*expression;
	int	counter;
	int	i;
	int	j;
	int	k;

	int isQuoted;
	int end;
	int start;
        char **expressions;
        char **result;

	if (!exp)
		return (NULL);
	i = 0;
	j = 0;
	k = 0;
	counter = count_expressions(exp,  gc, env);
	printf("counter :%d\n", counter + 1);
	expressions = ft_calloc(sizeof(char *), counter + 1, gc);
	while (exp[i])
	{
	    isQuoted = get_quote_type(exp, i);
	    start = i;
	    end = i + 1;
	    if (exp[start] && isQuoted)
	    {
		    start++;
		    end = start;
		    while (exp[end] && isQuoted != get_quote_type(exp, end))
			    end++;
	    }
	    else
	    {
		    end = i + 1;
		    while (exp[end] && isQuoted == get_quote_type(exp, end))
			    end++;
	    }
	    expression = ft_substr(exp, start,end - start, gc);
	    result = resplace_expading(expression, !isQuoted, gc, env, isQuoted != 1);
	    if (!isQuoted && result[0])
	    {
		    k = 0;
		    printf("result:%s\n", result[k]);
		    printf("j0:%d\n", k);
		    expressions[j] = ft_strjoin(expressions[j], result[k], gc);
		    if (result[k] != NULL)
		    {
			    j++;
			    k++;
		    }
		    printf("j1:%d\n", k);
		    while (result[k])
		    {
			    expressions[j] = ft_strjoin(expressions[j], result[k], gc);
			    printf("j2:%s\n", result[k]);
			    k++;
		    }
	    }
	    else if (isQuoted && result[0])
		    expressions[j] = ft_strjoin(expressions[j], result[0], gc);
	    i = end + (get_quote_type(exp, i) != 0);
	}
	return (expressions);
}
