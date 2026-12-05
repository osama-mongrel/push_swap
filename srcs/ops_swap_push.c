#include "push_swap.h"

void	sa(t_stack **lst, t_count *counter)
{
	swap(lst);
	counter->sa++;
	ft_putstr_fd("sa\n", 1);
}

void	sb(t_stack **lst, t_count *counter)
{
	swap(lst);
	counter->sb++;
	ft_putstr_fd("sb\n", 1);
}

void	ss(t_stack **a, t_stack **b, t_count *counter)
{
	swap(a);
	swap(b);
	counter->ss++;
	ft_putstr_fd("ss\n", 1);
}

void	pa(t_stack **b, t_stack **a, t_count *counter)
{
	push(b, a);
	counter->pa++;
	ft_putstr_fd("pa\n", 1);
}

void	pb(t_stack **a, t_stack **b, t_count *counter)
{
	push(a, b);
	counter->pb++;
	ft_putstr_fd("pb\n", 1);
}
