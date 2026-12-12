/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oabu-jal <oabu-jal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 13:57:17 by oabu-jal          #+#    #+#             */
/*   Updated: 2026/11/25 11:49:44 by oabu-jal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	error_exit(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

static void	bench_simple(t_config *cfg)
{
	if (!cfg->bench)
		return ;
	put_disorder_line(cfg->disorder);
	if (cfg->disorder < 0.2)
		ft_putstr_fd("[bench] strategy: Simple / O(n^2)\n", 2);
	else if (cfg->disorder >= 0.2 && cfg->disorder < 0.5)
		ft_putstr_fd("[bench] strategy: Medium / O(n√n)\n", 2);
	else if (cfg->disorder >= 0.5)
		ft_putstr_fd("[bench] strategy: Complex / O(n log n)\n", 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total_ops(cfg), 2);
	ft_putstr_fd("\n", 2);
	put_ops_swap_push(cfg);
	put_ops_rotate(cfg);
}

static void	sort(int *nums, t_config *cfg, size_t size)
{
	t_stack	a;
	size_t	i;

	ft_bzero(&a, sizeof(t_stack));
	i = 0;
	while (i < size)
		ft_add_back(&a, nums[i++]);
	cfg->disorder = compute_disorder(&a);
	if (cfg->disorder == 0.00)
	{
		bench_simple(cfg);
		ft_free_stack(&a);
		return ;
	}
	if (cfg->strategy == 1)
		selection_sort(&a, cfg);
	else if (cfg->strategy == 2)
		chunk_sort(&a, cfg);
	else if (cfg->strategy == 3)
		lis_sort(&a, cfg);
	else
		adaptive_sort(&a, cfg);
	ft_free_stack(&a);
}

int	main(int argc, char **argv)
{
	t_config	cfg;
	int			start;
	char		*arr;
	int			*nums;
	size_t		size;

	if (argc <= 1)
		return (0);
	ft_bzero(&cfg, sizeof(t_config));
	start = parse_flags(argc, argv, &cfg);
	if (start < 0)
		error_exit();
	if (start == argc)
		return (0);
	arr = arr_initialize(argc, argv, start);
	nums = validation(arr, &size);
	free(arr);
	if (!nums)
		error_exit();
	sort(nums, &cfg, size);
	free(nums);
	return (0);
}
