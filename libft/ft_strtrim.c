/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/28 19:55:49 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/10/08 10:19:02 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	countlen(char const *s1, char const *set)
{
	size_t	len;
	size_t	i;
	size_t	fcount;
	size_t	lcount;

	i = 0;
	fcount = 0;
	lcount = 0;
	len = ft_strlen(s1);
	if (len == 0)
		return (0);
	while (ft_strchr(set, s1[i]) && s1[i++])
		fcount++;
	i = len - 1;
	if (len == fcount)
		return (0);
	while (i > 0 && ft_strchr(set, s1[i]) && s1[i--])
		lcount++;
	len -= (fcount + lcount);
	return (len);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		newlen;
	char	*new;
	int		i;
	int		j;

	j = 0;
	i = 0;
	newlen = countlen(s1, set);
	new = malloc(newlen + 1);
	if (!new)
		return (NULL);
	if (!newlen)
	{
		new[0] = '\0';
		return (new);
	}
	while (ft_strchr(set, s1[i]))
		i++;
	while (j < newlen)
		new[j++] = s1[i++];
	new[j] = '\0';
	return (new);
}
