#include "push_swap.h"

static void	select_sort(t_stack **a, t_stack **b, int strategy,
		t_count *counter)
{
	if (stack_size(*a) <= 3)
		sort_three(a, counter);
	else if (strategy == SIMPLE)
		sort_simple(a, b, counter);
	else if (strategy == MEDIUM)
		sort_medium(a, b, counter);
	else if (strategy == COMPLEX)
		sort_complex(a, b, counter);
	else
		sort_adaptive(a, b, counter);
}

static void	run(t_stack **a, t_stack **b, int strategy, int bench)
{
	t_count	counter;
	double	disorder;

	counter_init(&counter);
	disorder = compute_disorder(*a);
	select_sort(a, b, strategy, &counter);
	if (bench)
	{
		print_disorder(disorder);
		print_strategy(strategy);
		print_counts(&counter);
	}
}

int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;
	int		strategy;
	int		bench;

	if (argc == 1)
		return (1);
	a = NULL;
	b = NULL;
	strategy = ADAPTIVE;
	bench = 0;
	parse_args(argc, argv, &a, parse_flags(argc, argv, &strategy, &bench));
	assign_ranks(a);
	if (!is_sorted(a))
		run(&a, &b, strategy, bench);
	stack_clear(a);
	stack_clear(b);
	return (0);
}
