/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 17:25:14 by djang             #+#    #+#             */
/*   Updated: 2025/04/15 17:25:16 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static inline bool	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

int	ft_atol_safe(const char *str, long *result)
{
	long	num;

	num = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '+')
		str++;
	else if (*str == '-')
		return (error_print("Not negative"));
	if (!is_digit(*str))
		return (error_print("Not a number"));
	while (is_digit(*str))
		num = num * 10 + (*str++ - '0');
	if (*str != '\0')
		return (error_print("Not a number"));
	if (num > INT_MAX)
		return (error_print("TOO Big Number"));
	*result = num;
	return (0);
}

int	parse_input(t_table *table, char **av)
{
	if (ft_atol_safe(av[1], &table->philo_nbr) != 0
		|| ft_atol_safe(av[2], &table->time_to_die) != 0
		|| ft_atol_safe(av[3], &table->time_to_eat) != 0
		|| ft_atol_safe(av[4], &table->time_to_sleep) != 0)
		return (error_print("Invalid input"));
	table->time_to_die *= 1e3;
	table->time_to_eat *= 1e3;
	table->time_to_sleep *= 1e3;
	if (table->philo_nbr <= 0 || table->time_to_die <= 0
		|| table->time_to_eat <= 0 || table->time_to_sleep <= 0)
		return (error_print("Invalid values"));
	table->nbr_limit_meals = -1;
	if (av[5])
	{
		if (ft_atol_safe(av[5], &table->nbr_limit_meals) != 0)
			return (error_print("Invalid values"));
		if (table->nbr_limit_meals <= 0)
			return (error_print("Invalid values"));
	}
	return (0);
}
