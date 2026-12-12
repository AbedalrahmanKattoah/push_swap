/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_arr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: omar </var/spool/mail/omar>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:44:45 by omar              #+#    #+#             */
/*   Updated: 2026/11/24 19:40:00 by omar             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	max_pos(t_stack *a, int max)
{
	t_node	*temp;
	int		i;

	temp = a->top;
	i = 0;
	while (i < a->size)
	{
		if (temp->lis == max)
			return (i);
		temp = temp->next;
		i++;
	}
	return (0);
}

int	*lis_arr(t_stack *a)
{
	int	*arr;
	int	pos;
	int	i;
	int	current_max;

	arr = get_int_array(a);
	if (!arr)
		return (NULL);
	pos = max_pos(a, find_biggest_lis(a));
	arr[0] = arr[pos];
	current_max = arr[pos];
	i = 1;
	pos++;
	while (pos < a->size)
	{
		if (arr[pos] > current_max)
		{
			current_max = arr[pos];
			arr[i] = current_max;
			i++;
		}
		pos++;
	}
	return (arr);
}

static int	in_lis(int *arr, int len, int value)
{
	int	i;

	i = 0;
	while (i < len)
	{
		if (arr[i] == value)
			return (1);
		i++;
	}
	return (0);
}

void	push_non_lis(t_stack *a, t_stack *b, int *arr, t_config *cfg)
{
	int	len;

	len = find_biggest_lis(a);
	while (a->size > len)
	{
		if (in_lis(arr, len, a->top->value))
		{
			ft_rotate(a);
			write(1, "ra\n", 3);
			cfg->ra++;
		}
		else
		{
			ft_push(a, b);
			write(1, "pb\n", 3);
			cfg->pb++;
		}
	}
}
