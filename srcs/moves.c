#include "push_swap.h"

void	swap(t_stack **lst)
{
	t_stack	*first;
	t_stack	*second;

	if (!*lst || !(*lst)->next)
		return ;
	first = *lst;
	second = (*lst)->next;
	*lst = second;
	first->next = second->next;
	second->next = first;
}

void	push(t_stack **src, t_stack **dst)
{
	t_stack	*node;

	if (!*src)
		return ;
	node = *src;
	*src = node->next;
	node->next = *dst;
	*dst = node;
}

void	rotate(t_stack **lst)
{
	t_stack	*last;
	t_stack	*first;

	if (!*lst || !(*lst)->next)
		return ;
	first = *lst;
	last = stack_last(first);
	last->next = first;
	*lst = first->next;
	first->next = NULL;
}

void	rev_rotate(t_stack **lst)
{
	t_stack	*before_last;
	t_stack	*last;

	if (!*lst || !(*lst)->next)
		return ;
	before_last = *lst;
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	before_last->next = NULL;
	last->next = *lst;
	*lst = last;
}
