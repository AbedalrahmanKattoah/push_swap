/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:56:55 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/19 13:56:58 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*remove_top_node(t_stack *src)
{
	t_node	*node;

	node = src->top;
	if (src->size == 1)
	{
		src->top = NULL;
	}
	else
	{
		node->prev->next = node->next;
		node->next->prev = node->prev;
		src->top = node->next;
	}
	src->size--;
	return (node);
}

void	insert_top_node(t_stack *dst, t_node *node)
{
	if (dst->size == 0)
	{
		dst->top = node;
		node->next = node;
		node->prev = node;
	}
	else
	{
		node->prev = dst->top->prev;
		node->next = dst->top;
		dst->top->prev->next = node;
		dst->top->prev = node;
		dst->top = node;
	}
	dst->size++;
}

// PUSH (pa / pb)
void	ft_push(t_stack *src, t_stack *dst)
{
	t_node	*node_to_move;

	if (!src || src->size == 0)
		return ;
	node_to_move = remove_top_node(src);
	insert_top_node(dst, node_to_move);
}
