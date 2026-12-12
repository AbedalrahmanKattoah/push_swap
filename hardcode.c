/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hardcode.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 01:17:14 by omar              #+#    #+#             */
/*   Updated: 2026/11/25 11:48:00 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_three(t_stack *a, t_config *cfg)
{
	int	x;
	int	y;
	int	z;

	x = a->top->value;
	y = a->top->next->value;
	z = a->top->prev->value;
	if (x > y && y < z && x < z)
		op_sa(a, cfg);
	else if (x > y && y > z)
	{
		op_sa(a, cfg);
		op_rra(a, cfg);
	}
	else if (x > y && y < z && x > z)
		op_ra(a, cfg);
	else if (x < y && y > z && x < z)
	{
		op_sa(a, cfg);
		op_ra(a, cfg);
	}
	else if (x < y && y > z && x > z)
		op_rra(a, cfg);
}

static int	min_pos(t_stack *a)
{
	t_node	*n;
	int		i;
	int		pos;
	int		min;

	n = a->top;
	min = n->value;
	pos = 0;
	i = 0;
	while (i < a->size)
	{
		if (n->value < min)
		{
			min = n->value;
			pos = i;
		}
		n = n->next;
		i++;
	}
	return (pos);
}

static void	push_min(t_stack *a, t_stack *b, t_config *cfg)
{
	int	pos;

	pos = min_pos(a);
	if (pos <= a->size / 2)
	{
		while (pos-- > 0)
			op_ra(a, cfg);
	}
	else
	{
		pos = a->size - pos;
		while (pos-- > 0)
			op_rra(a, cfg);
	}
	op_pb(a, b, cfg);
}

void	hardcode(t_stack *a, t_config *cfg)
{
	t_stack	b;

	ft_bzero(&b, sizeof(t_stack));
	if (a->size < 2)
		return ;
	if (a->size == 2)
	{
		if (a->top->value > a->top->next->value)
			op_sa(a, cfg);
		return ;
	}
	while (a->size > 3)
		push_min(a, &b, cfg);
	sort_three(a, cfg);
	while (b.size > 0)
		op_pa(a, &b, cfg);
	ft_free_stack(&b);
}
