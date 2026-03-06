/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 17:42:01 by djang             #+#    #+#             */
/*   Updated: 2025/04/15 17:42:05 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	gettime_safe(t_time_code time_code, long *result)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		return (error_print("gettimeofday failed"));
	if (time_code == SECOND)
		*result = tv.tv_sec + (tv.tv_usec / 1e6);
	else if (time_code == MILLISECOND)
		*result = (tv.tv_sec * 1e3) + (tv.tv_usec / 1e3);
	else if (time_code == MICROSECOND)
		*result = (tv.tv_sec * 1e6) + tv.tv_usec;
	else
		return (error_print("Wrong input to gettime"));
	return (0);
}

long	gettime(t_time_code time_code)
{
	long	result;
	int		ret;

	ret = gettime_safe(time_code, &result);
	if (ret != 0)
	{
		return (0);
	}
	return (result);
}

void	precise_usleep(long usec, t_table *table)
{
	long	start;
	long	elapsed;
	long	rem;

	start = gettime(MICROSECOND);
	while (gettime(MICROSECOND)- start < usec)
	{
		if (simulation_finished(table))
			break ;
		elapsed = gettime(MICROSECOND) - start;
		rem = usec - elapsed;
		if (rem > 1e3)
			usleep(rem / 2);
		else
			usleep(50);
	}
}

void	clean(t_table *table)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < table->philo_nbr)
	{
		philo = table->philos + i;
		pthread_mutex_destroy(&philo->philo_mutex);
		i++;
	}
	pthread_mutex_destroy(&table->write_mutex);
	pthread_mutex_destroy(&table->table_mutex);
	free(table->forks);
	free(table->philos);
}

int	error_print(const char *error)
{
	printf("%s\n", error);
	return (EXIT_FAILURE);
}
