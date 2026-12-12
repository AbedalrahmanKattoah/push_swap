/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:44:45 by omar              #+#    #+#             */
/*   Updated: 2026/11/24 19:40:00 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_both(t_stack *a, t_stack *b, t_cost *c, t_config *cfg)
{
	while (c->rrr)
	{
		ft_rev_rotate_both(a, b);
		write(1, "rrr\n", 4);
		cfg->rrr++;
		c->rrr--;
	}
	while (c->rr)
	{
		ft_rotate_both(a, b);
		write(1, "rr\n", 3);
		cfg->rr++;
		c->rr--;
	}
}

static void	rotate_b(t_stack *b, t_cost *c, t_config *cfg)
{
	while (c->rrb)
	{
		ft_rev_rotate(b);
		write(1, "rrb\n", 4);
		cfg->rrb++;
		c->rrb--;
	}
	while (c->rb)
	{
		ft_rotate(b);
		write(1, "rb\n", 3);
		cfg->rb++;
		c->rb--;
	}
}

static void	rotate_a(t_stack *a, t_cost *c, t_config *cfg)
{
	while (c->rra)
	{
		ft_rev_rotate(a);
		write(1, "rra\n", 4);
		cfg->rra++;
		c->rra--;
	}
	while (c->ra)
	{
		ft_rotate(a);
		write(1, "ra\n", 3);
		cfg->ra++;
		c->ra--;
	}
}

void	rotate_stacks(t_stack *a, t_stack *b, t_cost cheapest, t_config *cfg)
{
	rotate_both(a, b, &cheapest, cfg);
	rotate_b(b, &cheapest, cfg);
	rotate_a(a, &cheapest, cfg);
}
