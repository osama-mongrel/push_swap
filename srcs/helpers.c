#include "push_swap.h"

int	is_sorted(t_stack *a)
{
	while (a && a->next)
	{
		if (a->value > a->next->value)
			return (0);
		a = a->next;
	}
	return (1);
}

int	find_max(t_stack *lst)
{
	int	max;

	max = lst->value;
	while (lst)
	{
		if (max < lst->value)
			max = lst->value;
		lst = lst->next;
	}
	return (max);
}

int	find_min(t_stack *lst)
{
	int	min;

	min = lst->value;
	while (lst)
	{
		if (min > lst->value)
			min = lst->value;
		lst = lst->next;
	}
	return (min);
}

int	find_pos(t_stack *a, int value)
{
	int	i;

	i = 0;
	while (a)
	{
		if (value == a->value)
			return (i);
		a = a->next;
		i++;
	}
	return (-1);
}

void	assign_ranks(t_stack *a)
{
	t_stack	*node;
	t_stack	*current;
	int		count;

	current = a;
	while (current)
	{
		count = 0;
		node = a;
		while (node)
		{
			if (current->value > node->value)
				count++;
			node = node->next;
		}
		current->index = count;
		current = current->next;
	}
}
