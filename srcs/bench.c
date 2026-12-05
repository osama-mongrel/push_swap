#include "push_swap.h"

void	counter_init(t_count *counter)
{
	counter->sa = 0;
	counter->sb = 0;
	counter->ss = 0;
	counter->pa = 0;
	counter->pb = 0;
	counter->ra = 0;
	counter->rb = 0;
	counter->rr = 0;
	counter->rra = 0;
	counter->rrb = 0;
	counter->rrr = 0;
}

static void	put_count(char *name, int n)
{
	ft_putstr_fd(name, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(n, 2);
	ft_putchar_fd(' ', 2);
}

void	print_counts(t_count *c)
{
	int	total;

	total = c->sa + c->sb + c->ss + c->pa + c->pb;
	total += c->ra + c->rb + c->rr + c->rra + c->rrb + c->rrr;
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total, 2);
	ft_putstr_fd("\n[bench] ", 2);
	put_count("sa", c->sa);
	put_count("sb", c->sb);
	put_count("ss", c->ss);
	put_count("pa", c->pa);
	put_count("pb", c->pb);
	ft_putstr_fd("\n[bench] ", 2);
	put_count("ra", c->ra);
	put_count("rb", c->rb);
	put_count("rr", c->rr);
	put_count("rra", c->rra);
	put_count("rrb", c->rrb);
	put_count("rrr", c->rrr);
	ft_putstr_fd("\n", 2);
}

void	print_strategy(int strategy)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (strategy == SIMPLE)
		ft_putstr_fd("Simple / O(n^2)", 2);
	else if (strategy == MEDIUM)
		ft_putstr_fd("Medium / O(n\xe2\x88\x9an)", 2);
	else if (strategy == COMPLEX)
		ft_putstr_fd("Complex / O(n log n)", 2);
	else
		ft_putstr_fd("Adaptive", 2);
	ft_putstr_fd("\n", 2);
}

void	print_disorder(double disorder)
{
	int	hundredths;

	hundredths = (int)(disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(hundredths / 100, 2);
	ft_putchar_fd('.', 2);
	if (hundredths % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(hundredths % 100, 2);
	ft_putstr_fd("%\n", 2);
}
