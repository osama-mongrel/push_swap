#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "libft.h"

# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 3
# define ADAPTIVE 4

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}	t_stack;

typedef struct s_count
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_count;

/* stack_utils.c */
t_stack	*stack_new(int n);
t_stack	*stack_last(t_stack *lst);
void	stack_add_back(t_stack **lst, t_stack *new);
int		stack_size(t_stack *lst);
void	stack_clear(t_stack *lst);

/* parse_utils.c */
int		is_number(char *nbr);
int		is_dup(t_stack *lst, int n);
long	ft_atol(char *str);
void	error_exit(t_stack *lst);
void	split_error(char **pieces, t_stack **head);

/* parse.c */
int		parse_flags(int argc, char **argv, int *strategy, int *bench);
void	free_split(char **strs);
void	parse_one_arg(char *arg, t_stack **head);
void	parse_args(int argc, char **argv, t_stack **head, int i);

/* moves.c */
void	swap(t_stack **lst);
void	push(t_stack **src, t_stack **dst);
void	rotate(t_stack **lst);
void	rev_rotate(t_stack **lst);

/* ops_swap_push.c */
void	sa(t_stack **lst, t_count *counter);
void	sb(t_stack **lst, t_count *counter);
void	ss(t_stack **a, t_stack **b, t_count *counter);
void	pa(t_stack **b, t_stack **a, t_count *counter);
void	pb(t_stack **a, t_stack **b, t_count *counter);

/* ops_rotate.c */
void	ra(t_stack **lst, t_count *counter);
void	rb(t_stack **lst, t_count *counter);
void	rr(t_stack **a, t_stack **b, t_count *counter);

/* ops_rev_rotate.c */
void	rra(t_stack **lst, t_count *counter);
void	rrb(t_stack **lst, t_count *counter);
void	rrr(t_stack **a, t_stack **b, t_count *counter);

/* helpers.c */
int		is_sorted(t_stack *a);
int		find_max(t_stack *lst);
int		find_min(t_stack *lst);
int		find_pos(t_stack *a, int value);
void	assign_ranks(t_stack *a);

/* helpers_math.c */
void	bring_to_top_a(t_stack **a, int value, t_count *counter);
void	bring_to_top_b(t_stack **b, int value, t_count *counter);
int		square_root(int n);
int		count_bits(int n);

/* sort_simple.c */
void	sort_three(t_stack **a, t_count *counter);
void	sort_simple(t_stack **a, t_stack **b, t_count *counter);

/* sort_medium.c */
void	sort_medium_phase1(t_stack **a, t_stack **b, int chunk_size,
			t_count *counter);
void	sort_medium_phase2(t_stack **a, t_stack **b, t_count *counter);
void	sort_medium(t_stack **a, t_stack **b, t_count *counter);

/* sort_complex.c */
void	sort_complex(t_stack **a, t_stack **b, t_count *counter);

/* sort_adaptive.c */
double	compute_disorder(t_stack *a);
void	sort_adaptive(t_stack **a, t_stack **b, t_count *counter);

/* bench.c */
void	counter_init(t_count *counter);
void	print_counts(t_count *counter);
void	print_strategy(int strategy);
void	print_disorder(double disorder);

#endif
