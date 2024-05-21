#include "../minishell.h"
#include "exanding.h"

t_exanding  *create_expander_node(char *name, char *value)
{
    t_exanding  *expander;

    expander = malloc(sizeof(t_exanding));
    if (expander)
    {
        expander->name = name;
        expander->value = value;
        expander->next = NULL;
    }
    return (expander);
}

void    insert_expanding(t_exanding   **expanders,t_exanding    *node)
{
    t_exanding  *head;

    if (*expanders == NULL)
    {
        *expanders = node;
        return  ;
    }
    head = *expanders;
    while (head->next)
        head = head->next;
    head->next = node;
}

void    init_expading_list(t_exanding   **expanders)
{
    t_exanding  *first_node;

    first_node = create_expander_node("0", "bash");
    if (first_node == NULL)
        return ;
    insert_expanding(expanders, first_node);
}


char    *replace_value(char *expading)
{
    return "random_value";
}
