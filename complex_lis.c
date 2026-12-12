/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_lis.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:44:45 by omar              #+#    #+#             */
/*   Updated: 2026/11/24 19:40:00 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	*get_int_array(t_stack *a)
{
	t_node	*temp;
	int		*arr;
	int		i;

	temp = a->top;
	i = 0;
	arr = malloc(sizeof(int) * a->size);
	if (!arr)
		return (NULL);
	while (i < a->size)
	{
		arr[i] = temp->value;
		temp = temp->next;
		i++;
	}
	return (arr);
}

int	count_lis(t_stack *a, int index)
{
	int	*arr;
	int	current;
	int	counter;
	int	i;

	arr = get_int_array(a);
	if (!arr)
		return (0);
	current = arr[index];
	counter = 1;
	i = index + 1;
	while (i < a->size)
	{
		if (arr[i] > current)
		{
			current = arr[i];
			counter++;
		}
		i++;
	}
	free(arr);
	return (counter);
}

t_node	*return_node(t_stack *a, int index)
{
	t_node	*temp;
	int		i;

	temp = a->top;
	i = 0;
	while (i < index)
	{
		temp = temp->next;
		i++;
	}
	return (temp);
}

void	set_lis(t_stack *a)
{
	t_node	*temp;
	int		i;

	i = 0;
	while (i < a->size)
	{
		temp = return_node(a, i);
		temp->lis = count_lis(a, i);
		i++;
	}
}

int	find_biggest_lis(t_stack *a)
{
	t_node	*temp;
	int		max;
	int		i;

	temp = a->top;
	max = temp->lis;
	i = 0;
	while (i < a->size)
	{
		if (temp->lis > max)
			max = temp->lis;
		temp = temp->next;
		i++;
	}
	return (max);
}
