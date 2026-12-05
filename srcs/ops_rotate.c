#include "push_swap.h"

void	ra(t_stack **lst, t_count *counter)
{
	rotate(lst);
	counter->ra++;
	ft_putstr_fd("ra\n", 1);
}

void	rb(t_stack **lst, t_count *counter)
{
	rotate(lst);
	counter->rb++;
	ft_putstr_fd("rb\n", 1);
}

void	rr(t_stack **a, t_stack **b, t_count *counter)
{
	rotate(a);
	rotate(b);
	counter->rr++;
	ft_putstr_fd("rr\n", 1);
}
