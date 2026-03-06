/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 17:20:20 by djang             #+#    #+#             */
/*   Updated: 2025/04/15 17:20:22 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_table	table;
	int		ret;

	if (ac == 5 || ac == 6)
	{
		ret = parse_input(&table, av);
		if (ret != 0)
			return (ret);
		ret = data_init(&table);
		if (ret != 0)
			return (ret);
		ret = dinner_start(&table);
		clean(&table);
		return (ret);
	}
	else
		return (error_print("Wrong input\n"));
}
