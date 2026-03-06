/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 21:16:01 by djang             #+#    #+#             */
/*   Updated: 2025/04/15 21:16:03 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	create_philo_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philo_nbr)
	{
		if (pthread_create(&table->philos[i].thread_id, NULL, \
		&dinner_simulation, &table->philos[i]) != 0)
		{
			set_bool(&table->table_mutex, &table->end_simulation, true);
			while (--i >= 0)
				pthread_join(table->philos[i].thread_id, NULL);
			return (error_print("pthread_create failed"));
		}
		i++;
	}
	return (0);
}

void	join_philo_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philo_nbr)
	{
		pthread_join(table->philos[i].thread_id, NULL);
		i++;
	}
}

int	dinner_start(t_table *table)
{
	long	current_time;
	int		ret;

	if (table->nbr_limit_meals == 0)
		return (0);
	if (gettime_safe(MILLISECOND, &current_time))
		return (error_print("gettime_safe failed"));
	table->start_simulation = current_time;
	if (table->philo_nbr == 1)
	{
		ret = pthread_create(&table->philos[0].thread_id, NULL, \
						&lone_philo, &table->philos[0]);
		if (ret)
			return (error_print("pthread_create failed"));
	}
	else if (create_philo_threads(table))
		return (error_print("create_philo_threads failed"));
	set_bool(&table->table_mutex, &table->all_threads_ready, true);
	ret = pthread_create(&table->monitor, NULL, &monitor_dinner, table);
	if (ret)
		return (error_print("pthread_create failed"));
	join_philo_threads(table);
	set_bool(&table->table_mutex, &table->end_simulation, true);
	pthread_join(table->monitor, NULL);
	return (0);
}
