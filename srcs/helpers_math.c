#include "push_swap.h"

void	bring_to_top_a(t_stack **a, int value, t_count *counter)
{
	int	pos;
	int	size;

	pos = find_pos(*a, value);
	size = stack_size(*a);
	if (pos == 0)
		return ;
	if (pos <= size / 2)
		ra(a, counter);
	else
		rra(a, counter);
	bring_to_top_a(a, value, counter);
}

void	bring_to_top_b(t_stack **b, int value, t_count *counter)
{
	int	pos;
	int	size;

	pos = find_pos(*b, value);
	size = stack_size(*b);
	if (pos == 0)
		return ;
	if (pos <= size / 2)
		rb(b, counter);
	else
		rrb(b, counter);
	bring_to_top_b(b, value, counter);
}

int	square_root(int n)
{
	int	i;

	i = 1;
	while (i * i < n)
		i++;
	return (i);
}

int	count_bits(int n)
{
	int	i;

	i = 0;
	while (n > 0)
	{
		i++;
		n /= 2;
	}
	return (i);
}
