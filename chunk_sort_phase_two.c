/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort_phase_tow.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:25:43 by omar              #+#    #+#             */
/*   Updated: 2026/11/20 16:46:13 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_max_pos(t_stack *b)
{
	t_node	*node;
	int		max;
	int		pos;
	int		i;

	node = b->top;
	max = node->index;
	pos = 0;
	i = 0;
	while (i < b->size)
	{
		if (node->index > max)
		{
			max = node->index;
			pos = i;
		}
		node = node->next;
		i++;
	}
	return (pos);
}

static void	rotate_b_to_top(t_stack *b, int pos, t_config *cfg)
{
	if (pos <= b->size / 2)
	{
		while (pos-- > 0)
		{
			ft_rotate(b);
			write(1, "rb\n", 3);
			cfg->rb++;
		}
	}
	else
	{
		pos = b->size - pos;
		while (pos-- > 0)
		{
			ft_rev_rotate(b);
			write(1, "rrb\n", 4);
			cfg->rrb++;
		}
	}
}

void	phase_two(t_stack *a, t_stack *b, t_config *cfg)
{
	while (b->size > 0)
	{
		rotate_b_to_top(b, find_max_pos(b), cfg);
		ft_push(b, a);
		write(1, "pa\n", 3);
		cfg->pa++;
	}
}
