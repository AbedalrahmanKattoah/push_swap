/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_cost.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:44:45 by omar              #+#    #+#             */
/*   Updated: 2026/11/24 19:40:00 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	cost_for_b_top(t_stack *b, t_node *node, t_cost *cost)
{
	int		current_pos;
	t_node	*temp;

	temp = b->top;
	current_pos = 0;
	while (current_pos < b->size)
	{
		if (node->value == temp->value)
			break ;
		temp = temp->next;
		current_pos++;
	}
	if (current_pos > b->size / 2)
		cost->rrb = b->size - current_pos;
	else
		cost->rb = current_pos;
}

int	find_target(t_stack *a, int value)
{
	t_node	*temp;
	t_node	*next;
	int		pos;

	temp = a->top;
	pos = 0;
	while (pos < a->size)
	{
		next = temp->next;
		if (!next)
			next = a->top;
		if (temp->value < value && value < next->value)
			return ((pos + 1) % a->size);
		if (temp->value > next->value && (value > temp->value
				|| value < next->value))
			return ((pos + 1) % a->size);
		temp = temp->next;
		pos++;
	}
	return (0);
}

void	cost_for_a_top(t_stack *a, t_node *node, t_cost *cost)
{
	int	right_pos;

	right_pos = find_target(a, node->value);
	if (right_pos > a->size / 2)
		cost->rra = a->size - right_pos;
	else
		cost->ra = right_pos;
}

t_cost	*calculate_costs(t_stack *a, t_stack *b)
{
	t_cost	*cost;
	t_node	*temp;
	int		i;

	i = 0;
	cost = ft_calloc(b->size, sizeof(t_cost));
	if (!cost)
		return (NULL);
	temp = b->top;
	while (i < b->size)
	{
		cost_for_b_top(b, temp, &cost[i]);
		cost_for_a_top(a, temp, &cost[i]);
		temp = temp->next;
		i++;
	}
	return (cost);
}
