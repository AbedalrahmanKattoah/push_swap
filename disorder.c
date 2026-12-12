/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:03:30 by omar              #+#    #+#             */
/*   Updated: 2026/11/20 10:04:08 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* disorder.c */
#include "push_swap.h"

static long	count_from(t_node *start, int remaining)
{
	t_node	*j;
	long	mistakes;

	mistakes = 0;
	j = start->next;
	while (remaining > 0)
	{
		if (start->value > j->value)
			mistakes++;
		j = j->next;
		remaining--;
	}
	return (mistakes);
}

double	compute_disorder(t_stack *a)
{
	t_node	*cur;
	long	mistakes;
	long	total;
	int		idx;

	if (a->size < 2)
		return (0.0);
	mistakes = 0;
	idx = 0;
	cur = a->top;
	while (idx < a->size - 1)
	{
		mistakes += count_from(cur, a->size - 1 - idx);
		cur = cur->next;
		idx++;
	}
	total = (long)a->size * (a->size - 1) / 2;
	return ((double)mistakes / (double)total);
}
