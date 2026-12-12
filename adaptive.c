/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:28:59 by omar              #+#    #+#             */
/*   Updated: 2026/11/24 18:04:36 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* adaptive.c */
#include "push_swap.h"

void	adaptive_sort(t_stack *a, t_config *cfg)
{
	double	disorder;

	disorder = compute_disorder(a);
	if (disorder < 0.2)
		selection_sort(a, cfg);
	else if (disorder < 0.5)
		chunk_sort(a, cfg);
	else
		lis_sort(a, cfg);
}
