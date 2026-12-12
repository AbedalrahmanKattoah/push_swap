/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:57:28 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/19 13:57:41 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_blank(char *s)
{
	while (*s == ' ')
		s++;
	return (!*s);
}

static char	*append(char *old, char *add)
{
	char	*tmp;
	char	*res;

	tmp = ft_strjoin(old, " ");
	free(old);
	if (!tmp)
		return (NULL);
	res = ft_strjoin(tmp, add);
	free(tmp);
	return (res);
}

char	*arr_initialize(int argc, char **argv, int start)
{
	char	*arr;

	arr = ft_strdup("");
	while (arr && start < argc)
	{
		if (is_blank(argv[start]))
		{
			free(arr);
			return (NULL);
		}
		arr = append(arr, argv[start++]);
	}
	return (arr);
}
