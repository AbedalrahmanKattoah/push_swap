/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:58:03 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/25 11:49:19 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *a)
{
	t_node	*node;
	int		min;
	int		pos;
	int		i;
	int		found;

	node = a->top;
	pos = 0;
	min = 0;
	found = 0;
	i = 0;
	while (i < a->size)
	{
		if (node->index == -1 && (!found || node->value < min))
		{
			min = node->value;
			pos = i;
			found = 1;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

static void	set_index(t_stack *a, int pos, int index)
{
	t_node	*node;

	node = a->top;
	while (pos-- > 0)
		node = node->next;
	node->index = index;
}

static void	bench_medium(t_config *cfg)
{
	if (!cfg->bench)
		return ;
	put_disorder_line(cfg->disorder);
	ft_putstr_fd("[bench] strategy: Medium / O(n√n)\n", 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total_ops(cfg), 2);
	ft_putstr_fd("\n", 2);
	put_ops_swap_push(cfg);
	put_ops_rotate(cfg);
}

void	chunk_sort(t_stack *a, t_config *cfg)
{
	t_stack	b;
	int		i;
	int		current_min_pos;

	b.top = NULL;
	b.size = 0;
	i = 0;
	if (a->size <= 5)
	{
		hardcode(a, cfg);
		bench_medium(cfg);
		return ;
	}
	while (i < a->size)
	{
		current_min_pos = find_min_pos(a);
		set_index(a, current_min_pos, i);
		i++;
	}
	phase_one(a, &b, cfg);
	phase_two(a, &b, cfg);
	bench_medium(cfg);
	ft_free_stack(&b);
}
