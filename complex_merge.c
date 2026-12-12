/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_merge.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:44:45 by omar              #+#    #+#             */
/*   Updated: 2026/11/24 19:40:00 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	merge_rev(t_cost *c)
{
	if (c->rra < c->rrb)
		c->rrr = c->rra;
	else
		c->rrr = c->rrb;
	c->rra -= c->rrr;
	c->rrb -= c->rrr;
}

static void	merge_rot(t_cost *c)
{
	if (c->ra < c->rb)
		c->rr = c->ra;
	else
		c->rr = c->rb;
	c->ra -= c->rr;
	c->rb -= c->rr;
}

void	initialize_cost(t_cost *cost, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		merge_rev(&cost[i]);
		merge_rot(&cost[i]);
		cost[i].total_cost = cost[i].ra + cost[i].rb + cost[i].rra + cost[i].rrb
			+ cost[i].rr + cost[i].rrr;
		i++;
	}
}

t_cost	find_cheapest(t_cost *cost, int size)
{
	int		i;
	t_cost	cheapest_cost;

	i = 1;
	cheapest_cost = cost[0];
	while (i < size)
	{
		if (cost[i].total_cost < cheapest_cost.total_cost)
			cheapest_cost = cost[i];
		i++;
	}
	return (cheapest_cost);
}
