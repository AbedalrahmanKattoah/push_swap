/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:56:12 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/25 12:49:36 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*ft_createnode(int value)
{
	t_node	*new;

	new = (t_node *)malloc(sizeof(t_node));
	if (!new)
		return (NULL);
	new->value = value;
	new->index = -1;
	new->next = new;
	new->prev = new;
	return (new);
}

void	ft_add_back(t_stack *stack, int value)
{
	t_node	*new;
	t_node	*tail;

	new = ft_createnode(value);
	if (!new)
		return ;
	if (!stack->top)
	{
		stack->top = new;
	}
	else
	{
		tail = stack->top->prev;
		tail->next = new;
		new->prev = tail;
		new->next = stack->top;
		stack->top->prev = new;
	}
	stack->size++;
}

void	ft_free_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*next_node;

	if (!stack || !stack->top)
		return ;
	current = stack->top;
	stack->top->prev->next = NULL;
	while (current)
	{
		next_node = current->next;
		free(current);
		current = next_node;
	}
	stack->top = NULL;
	stack->size = 0;
}
