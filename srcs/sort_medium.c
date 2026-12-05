#include "push_swap.h"

void	sort_medium_phase1(t_stack **a, t_stack **b, int chunk_size,
		t_count *counter)
{
	int	limit;

	limit = chunk_size;
	while (*a)
	{
		if ((*a)->index < limit)
			pb(a, b, counter);
		else
			ra(a, counter);
		if (stack_size(*b) == limit)
			limit += chunk_size;
	}
}

void	sort_medium_phase2(t_stack **a, t_stack **b, t_count *counter)
{
	int	max;

	while (*b)
	{
		max = find_max(*b);
		bring_to_top_b(b, max, counter);
		pa(b, a, counter);
	}
}

void	sort_medium(t_stack **a, t_stack **b, t_count *counter)
{
	int	chunk_size;

	chunk_size = 3 * square_root(stack_size(*a)) / 2;
	sort_medium_phase1(a, b, chunk_size, counter);
	sort_medium_phase2(a, b, counter);
}
