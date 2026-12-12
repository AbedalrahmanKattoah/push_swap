/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:57:02 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/25 12:48:35 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"
# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

# define BENCH 5

typedef struct s_node
{
	int				value;
	int				index;
	int				lis;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	int		size;
}	t_stack;

typedef struct s_config
{
	double	disorder;
	int		strategy;
	int		bench;
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
}	t_config;

typedef struct s_cost
{
	int	ra;
	int	rb;
	int	rra;
	int	rrb;
	int	rr;
	int	rrr;
	int	total_cost;
}	t_cost;

/* Core stack & node management */
t_node	*ft_createnode(int value);
void	ft_add_back(t_stack *stack, int value);
void	ft_add_top(t_stack *stack, int value);
void	ft_delete_top(t_stack *stack);
void	ft_free_stack(t_stack *stack);

/* Basic operations */
void	ft_swap(t_stack *stack);
void	ft_rotate(t_stack *stack);
void	ft_rev_rotate(t_stack *stack);
void	ft_push(t_stack *src, t_stack *dst);

/* Combined operations */
void	ft_rotate_both(t_stack *a, t_stack *b);
void	ft_rev_rotate_both(t_stack *a, t_stack *b);

/* Input validation */
int		parse_flags(int argc, char **argv, t_config *cfg);
char	*arr_initialize(int argc, char **argv, int start);
int		safe_atoi(char *s, int *out);
int		has_duplicate(int *a, size_t n);
int		*validation(char *arr, size_t *size);

/* Selection sort */
void	selection_sort(t_stack *a, t_config *cfg);

/* Chunk sort */
void	chunk_sort(t_stack *a, t_config *cfg);
void	phase_one(t_stack *a, t_stack *b, t_config *cfg);
void	phase_two(t_stack *a, t_stack *b, t_config *cfg);

/* Adaptive sort */
void	adaptive_sort(t_stack *a, t_config *cfg);
double	compute_disorder(t_stack *a);

/* Benchmark */
void	put_disorder_line(double d);
int		total_ops(t_config *cfg);
void	put_ops_swap_push(t_config *cfg);
void	put_ops_rotate(t_config *cfg);

/* Complex sort */
void	lis_sort(t_stack *a, t_config *cfg);
void	push_cheapest(t_stack *a, t_stack *b, t_config *cfg);
int		max_pos(t_stack *a, int max);
int		*lis_arr(t_stack *a);
void	push_non_lis(t_stack *a, t_stack *b, int *arr, t_config *cfg);
t_cost	*calculate_costs(t_stack *a, t_stack *b);
void	cost_for_a_top(t_stack *a, t_node *node, t_cost *cost);
int		find_target(t_stack *a, int value);
void	cost_for_b_top(t_stack *b, t_node *node, t_cost *cost);
int		find_biggest_lis(t_stack *a);
void	set_lis(t_stack *a);
t_node	*return_node(t_stack *a, int index);
int		count_lis(t_stack *a, int index);
int		*get_int_array(t_stack *a);
t_cost	find_cheapest(t_cost *cost, int size);
void	initialize_cost(t_cost *cost, int size);
void	rotate_stacks(t_stack *a, t_stack *b, t_cost cheapest,
			t_config *cfg);

/* Hardcode */
void	hardcode(t_stack *a, t_config *cfg);

/* Hardcode operations */
void	op_sa(t_stack *a, t_config *cfg);
void	op_ra(t_stack *a, t_config *cfg);
void	op_rra(t_stack *a, t_config *cfg);
void	op_pa(t_stack *a, t_stack *b, t_config *cfg);
void	op_pb(t_stack *a, t_stack *b, t_config *cfg);

#endif
