/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hardcode_ops.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 10:37:33 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/25 10:48:13 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	op_sa(t_stack *a, t_config *cfg)
{
	ft_swap(a);
	write(1, "sa\n", 3);
	cfg->sa++;
}

void	op_ra(t_stack *a, t_config *cfg)
{
	ft_rotate(a);
	write(1, "ra\n", 3);
	cfg->ra++;
}

void	op_rra(t_stack *a, t_config *cfg)
{
	ft_rev_rotate(a);
	write(1, "rra\n", 4);
	cfg->rra++;
}

void	op_pa(t_stack *a, t_stack *b, t_config *cfg)
{
	ft_push(b, a);
	write(1, "pa\n", 3);
	cfg->pa++;
}

void	op_pb(t_stack *a, t_stack *b, t_config *cfg)
{
	ft_push(a, b);
	write(1, "pb\n", 3);
	cfg->pb++;
}
