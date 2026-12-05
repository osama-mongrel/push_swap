#include "push_swap.h"

void	rra(t_stack **lst, t_count *counter)
{
	rev_rotate(lst);
	counter->rra++;
	ft_putstr_fd("rra\n", 1);
}

void	rrb(t_stack **lst, t_count *counter)
{
	rev_rotate(lst);
	counter->rrb++;
	ft_putstr_fd("rrb\n", 1);
}

void	rrr(t_stack **a, t_stack **b, t_count *counter)
{
	rev_rotate(a);
	rev_rotate(b);
	counter->rrr++;
	ft_putstr_fd("rrr\n", 1);
}
