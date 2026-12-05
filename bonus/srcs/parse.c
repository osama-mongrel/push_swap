#include "checker.h"

void    free_split(char **strs)
{
    int i;

    i = 0;
    while (strs[i])
        free(strs[i++]);
    free(strs);
}

void    parse_one_arg(char  *arg, t_stack **a)
{
    t_stack *new;
    int     i;
    long    n;
    char    **pieces;

    pieces = ft_split(arg, ' ');
    if (!pieces)
        error_exit(*a);
    if (!*pieces)
        split_error(pieces, a);
    i = 0;
    while (pieces[i])
    {
        if (!is_number(pieces[i]))
            split_error(pieces, a);
        n = ft_atol(pieces[i++]);
        if (n > INT_MAX || n < INT_MIN || is_dup(*a, n))
            split_error(pieces, a);
        new = stack_new((int)n);
        if (!new)
            split_error(pieces, a);
        stack_add_back(a, new);
    }
    free_split(pieces);
}

void    parse_args(int argc, char **argv, t_stack **a)
{
    int i;

    i = 0;
    while (i < argc)
        parse_one_arg(argv[i++], a);
}