#include "push_swap.h"

double	compute_disorder(t_stack *a)
{
	int		mistakes;
	int		total_pairs;
	t_stack	*curr;

	if (!a || !a->next)
		return (0);
	mistakes = 0;
	total_pairs = 0;
	while (a && a->next)
	{
		curr = a->next;
		while (curr)
		{
			total_pairs++;
			if (a->value > curr->value)
				mistakes++;
			curr = curr->next;
		}
		a = a->next;
	}
	return ((double)mistakes / total_pairs);
}

void	sort_adaptive(t_stack **a, t_stack **b, t_count *counter)
{
	double	disorder;

	if (stack_size(*a) <= 5)
	{
		sort_simple(a, b, counter);
		return ;
	}
	disorder = compute_disorder(*a);
	if (disorder < 0.2)
		sort_simple(a, b, counter);
	else if (disorder < 0.5)
		sort_medium(a, b, counter);
	else
		sort_complex(a, b, counter);
}
