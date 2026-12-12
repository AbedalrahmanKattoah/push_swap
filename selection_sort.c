/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:56:48 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/25 11:47:02 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *a)
{
	t_node	*node;
	int		min;
	int		pos;
	int		i;

	node = a->top;
	min = node->value;
	pos = 0;
	i = 0;
	while (i < a->size)
	{
		if (node->value < min)
		{
			min = node->value;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

static void	rotate_a_to_top(t_stack *a, int pos, t_config *cfg)
{
	if (pos <= a->size / 2)
	{
		while (pos-- > 0)
		{
			ft_rotate(a);
			write(1, "ra\n", 3);
			cfg->ra++;
		}
	}
	else
	{
		pos = a->size - pos;
		while (pos-- > 0)
		{
			ft_rev_rotate(a);
			write(1, "rra\n", 4);
			cfg->rra++;
		}
	}
}

static void	bench_simple(t_config *cfg)
{
	if (!cfg->bench)
		return ;
	put_disorder_line(cfg->disorder);
	ft_putstr_fd("[bench] strategy: Simple / O(n^2)\n", 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total_ops(cfg), 2);
	ft_putstr_fd("\n", 2);
	put_ops_swap_push(cfg);
	put_ops_rotate(cfg);
}

void	selection_sort(t_stack *a, t_config *cfg)
{
	t_stack	b;

	b.top = NULL;
	b.size = 0;
	if (a->size <= 5)
	{
		hardcode(a, cfg);
		bench_simple(cfg);
		return ;
	}
	while (a->size > 0)
	{
		rotate_a_to_top(a, find_min_pos(a), cfg);
		ft_push(a, &b);
		write(1, "pb\n", 3);
		cfg->pb++;
	}
	while (b.size > 0)
	{
		ft_push(&b, a);
		write(1, "pa\n", 3);
		cfg->pa++;
	}
	bench_simple(cfg);
	ft_free_stack(&b);
}
