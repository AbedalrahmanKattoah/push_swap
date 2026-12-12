/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:44:45 by omar              #+#    #+#             */
/*   Updated: 2026/11/25 11:47:36 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	min_pos(t_stack *a)
{
	t_node	*temp;
	int		i;
	int		pos;
	int		min;

	temp = a->top;
	min = temp->value;
	pos = 0;
	i = 0;
	while (i < a->size)
	{
		if (temp->value < min)
		{
			min = temp->value;
			pos = i;
		}
		temp = temp->next;
		i++;
	}
	return (pos);
}

static void	final_rotate(t_stack *a, t_stack *b, t_config *cfg)
{
	t_cost	c;
	int		pos;

	ft_bzero(&c, sizeof(t_cost));
	pos = min_pos(a);
	if (pos > a->size / 2)
		c.rra = a->size - pos;
	else
		c.ra = pos;
	rotate_stacks(a, b, c, cfg);
}

void	push_cheapest(t_stack *a, t_stack *b, t_config *cfg)
{
	t_cost	*cost;
	t_cost	cheapest_cost;

	while (b->size)
	{
		cost = calculate_costs(a, b);
		if (!cost)
			return ;
		initialize_cost(cost, b->size);
		cheapest_cost = find_cheapest(cost, b->size);
		free(cost);
		rotate_stacks(a, b, cheapest_cost, cfg);
		ft_push(b, a);
		write(1, "pa\n", 3);
		cfg->pa++;
	}
}

static void	bench_complex(t_config *cfg)
{
	if (!cfg->bench)
		return ;
	put_disorder_line(cfg->disorder);
	ft_putstr_fd("[bench] strategy: Complex / O(n log n)\n", 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total_ops(cfg), 2);
	ft_putstr_fd("\n", 2);
	put_ops_swap_push(cfg);
	put_ops_rotate(cfg);
}

void	lis_sort(t_stack *a, t_config *cfg)
{
	t_stack	b;
	int		*arr;

	if (a->size <= 5)
	{
		hardcode(a, cfg);
		bench_complex(cfg);
		return ;
	}
	ft_bzero(&b, sizeof(t_stack));
	set_lis(a);
	arr = lis_arr(a);
	if (!arr)
		return ;
	push_non_lis(a, &b, arr, cfg);
	free(arr);
	push_cheapest(a, &b, cfg);
	final_rotate(a, &b, cfg);
	bench_complex(cfg);
	ft_free_stack(&b);
}
