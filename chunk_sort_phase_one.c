/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunk_sort_phase_one.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:26:25 by omar              #+#    #+#             */
/*   Updated: 2026/11/20 18:25:10 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_sqrt(int n)
{
	int	i;

	if (n <= 0)
		return (0);
	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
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

static int	find_in_range(t_stack *a, int start, int end)
{
	t_node	*node;
	int		i;

	node = a->top;
	i = 0;
	while (i < a->size)
	{
		if (node->index >= start && node->index < end)
			return (i);
		node = node->next;
		i++;
	}
	return (-1);
}

void	phase_one(t_stack *a, t_stack *b, t_config *cfg)
{
	int	chunk_size;
	int	start;
	int	pos;

	chunk_size = ft_sqrt(a->size);
	if (chunk_size * chunk_size < a->size)
		chunk_size++;
	start = 0;
	while (a->size > 0)
	{
		pos = find_in_range(a, start, start + chunk_size);
		if (pos == -1)
			start += chunk_size;
		else
		{
			rotate_a_to_top(a, pos, cfg);
			ft_push(a, b);
			write(1, "pb\n", 3);
			cfg->pb++;
		}
	}
}
