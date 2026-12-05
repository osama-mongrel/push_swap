#include "checker.h"

void    apply_instructions(t_stack **a, t_stack **b)
{
    char    *line;

    line = get_next_line(1);
    while (line)
    {
        apply_one_instruction(a, b, line);
        free(line);
        line = get_next_line(1);
    }
}

int main(int argc, char **argv)
{
    t_stack *a;
    t_stack *b;

    if (argc == 1)
        return (1);
    a = NULL;
    b = NULL;
    parse_args(argc, argv, &a);
    apply_instructions(a, b);
    if (is_sorted(a))
        ft_putstr_fd("OK\n", 1);
    else
        ft_putstr_fd("KO\n", 1);
    stack_clear(a);
    stack_clear(b);
    return (0);
}