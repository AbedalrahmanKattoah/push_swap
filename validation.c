/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:56:30 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/19 13:56:32 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	ft_strlen_double(char **str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

static void	free_all(char **sstr, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
		free(sstr[i++]);
	free(sstr);
}

static int	*to_ints(char **tokens, size_t len)
{
	int		*res;
	size_t	i;

	res = malloc(sizeof(int) * len);
	if (!res)
		return (NULL);
	i = 0;
	while (i < len)
	{
		if (!safe_atoi(tokens[i], &res[i]))
		{
			free(res);
			return (NULL);
		}
		i++;
	}
	return (res);
}

int	*validation(char *arr, size_t *size)
{
	char	**tokens;
	int		*nums;

	if (!arr)
		return (NULL);
	tokens = ft_split(arr, ' ');
	if (!tokens)
		return (NULL);
	*size = ft_strlen_double(tokens);
	nums = to_ints(tokens, *size);
	free_all(tokens, *size);
	if (nums && has_duplicate(nums, *size))
	{
		free(nums);
		return (NULL);
	}
	return (nums);
}
