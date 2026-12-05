#include "push_swap.h"

void	sort_three(t_stack **a, t_count *counter)
{
	int	max;

	max = find_max(*a);
	if (max == (*a)->value)
		ra(a, counter);
	else if (max == (*a)->next->value)
		rra(a, counter);
	if ((*a)->value > (*a)->next->value)
		sa(a, counter);
}

void	sort_simple(t_stack **a, t_stack **b, t_count *counter)
{
	int	min;

	while (stack_size(*a) > 3)
	{
		min = find_min(*a);
		bring_to_top_a(a, min, counter);
		pb(a, b, counter);
	}
	sort_three(a, counter);
	while (*b)
		pa(b, a, counter);
}
