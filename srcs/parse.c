#include "push_swap.h"

static int	is_flag(char *arg, char *flag)
{
	return (ft_strncmp(arg, flag, ft_strlen(flag) + 1) == 0);
}

int	parse_flags(int argc, char **argv, int *strategy, int *bench)
{
	int	i;

	i = 1;
	while (i < argc && ft_strncmp(argv[i], "--", 2) == 0)
	{
		if (is_flag(argv[i], "--simple"))
			*strategy = SIMPLE;
		else if (is_flag(argv[i], "--medium"))
			*strategy = MEDIUM;
		else if (is_flag(argv[i], "--complex"))
			*strategy = COMPLEX;
		else if (is_flag(argv[i], "--adaptive"))
			*strategy = ADAPTIVE;
		else if (is_flag(argv[i], "--bench"))
			*bench = 1;
		else
			error_exit(NULL);
		i++;
	}
	return (i);
}

void	free_split(char **strs)
{
	int	i;

	i = 0;
	while (strs[i])
		free(strs[i++]);
	free(strs);
}

void	parse_one_arg(char *arg, t_stack **a)
{
	int		i;
	t_stack	*new;
	long	n;
	char	**pieces;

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

void	parse_args(int argc, char **argv, t_stack **a, int i)
{
	if (i == argc)
		exit(EXIT_SUCCESS);
	while (i < argc)
		parse_one_arg(argv[i++], a);
}
