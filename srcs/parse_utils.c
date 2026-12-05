#include "push_swap.h"

int	is_number(char *nbr)
{
	int	i;

	i = 0;
	if (nbr[i] == '-' || nbr[i] == '+')
		i++;
	if (!nbr[i])
		return (0);
	while (nbr[i])
	{
		if (!ft_isdigit(nbr[i]))
			return (0);
		i++;
	}
	return (1);
}

int	is_dup(t_stack *lst, int n)
{
	while (lst)
	{
		if (lst->value == n)
			return (1);
		lst = lst->next;
	}
	return (0);
}

long	ft_atol(char *str)
{
	long	n;
	int		sign;
	int		i;

	n = 0;
	sign = 1;
	i = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (ft_isdigit(str[i]))
	{
		n = n * 10 + (str[i] - '0');
		if (n > (long)INT_MAX + 1)
			break ;
		i++;
	}
	return (n * sign);
}

void	error_exit(t_stack *lst)
{
	ft_putstr_fd("Error\n", 2);
	stack_clear(lst);
	exit(EXIT_FAILURE);
}

void	split_error(char **pieces, t_stack **head)
{
	free_split(pieces);
	error_exit(*head);
}