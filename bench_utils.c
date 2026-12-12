/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:35:47 by omar              #+#    #+#             */
/*   Updated: 2026/11/20 11:47:15 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* bench_utils.c */
#include "push_swap.h"

void	put_disorder_line(double d)
{
	int	hundredths;

	hundredths = (int)(d * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(hundredths / 100, 2);
	ft_putstr_fd(".", 2);
	if (hundredths % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd(hundredths % 100, 2);
	ft_putstr_fd("%\n", 2);
}

static void	put_stat(char *name, int value)
{
	ft_putstr_fd(name, 2);
	ft_putnbr_fd(value, 2);
}

int	total_ops(t_config *cfg)
{
	return (cfg->sa + cfg->sb + cfg->ss + cfg->pa + cfg->pb + cfg->ra + cfg->rb
		+ cfg->rr + cfg->rra + cfg->rrb + cfg->rrr);
}

void	put_ops_swap_push(t_config *cfg)
{
	ft_putstr_fd("[bench]", 2);
	put_stat(" sa: ", cfg->sa);
	put_stat(" sb: ", cfg->sb);
	put_stat(" ss: ", cfg->ss);
	put_stat(" pa: ", cfg->pa);
	put_stat(" pb: ", cfg->pb);
	ft_putstr_fd("\n", 2);
}

void	put_ops_rotate(t_config *cfg)
{
	ft_putstr_fd("[bench]", 2);
	put_stat(" ra: ", cfg->ra);
	put_stat(" rb: ", cfg->rb);
	put_stat(" rr: ", cfg->rr);
	put_stat(" rra: ", cfg->rra);
	put_stat(" rrb: ", cfg->rrb);
	put_stat(" rrr: ", cfg->rrr);
	ft_putstr_fd("\n", 2);
}
