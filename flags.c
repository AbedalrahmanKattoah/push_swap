/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flags.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:57:50 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/19 13:57:59 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_flag_arg(char *s)
{
	return (s[0] == '-' && s[1] == '-');
}

static int	flag_kind(char *s)
{
	if (!ft_strncmp(s, "--simple", 9))
		return (1);
	if (!ft_strncmp(s, "--medium", 9))
		return (2);
	if (!ft_strncmp(s, "--complex", 10))
		return (3);
	if (!ft_strncmp(s, "--adaptive", 11))
		return (4);
	if (!ft_strncmp(s, "--bench", 8))
		return (BENCH);
	return (0);
}

static int	set_flag(int kind, t_config *cfg)
{
	if (kind == BENCH && !cfg->bench)
		cfg->bench = 1;
	else if (kind != BENCH && !cfg->strategy)
		cfg->strategy = kind;
	else
		return (0);
	return (1);
}

int	parse_flags(int argc, char **argv, t_config *cfg)
{
	int	i;
	int	kind;

	i = 1;
	while (i <= 2 && i < argc && is_flag_arg(argv[i]))
	{
		kind = flag_kind(argv[i]);
		if (!kind || !set_flag(kind, cfg))
			return (-1);
		i++;
	}
	if (!cfg->strategy)
		cfg->strategy = 4;
	return (i);
}
