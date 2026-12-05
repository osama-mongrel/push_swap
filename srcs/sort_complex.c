#include "push_swap.h"

void	sort_complex(t_stack **a, t_stack **b, t_count *counter)
{
	int	size;
	int	bit_count;
	int	i;
	int	j;

	size = stack_size(*a);
	bit_count = count_bits(size - 1);
	i = 0;
	while (i < bit_count)
	{
		j = 0;
		while (j < size)
		{
			if (((*a)->index >> i) & 1)
				ra(a, counter);
			else
				pb(a, b, counter);
			j++;
		}
		while (*b)
			pa(b, a, counter);
		i++;
	}
}
