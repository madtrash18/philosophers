/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 19:48:05 by djang             #+#    #+#             */
/*   Updated: 2025/04/15 19:48:09 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	assign_fork(t_philo *philo, t_fork *fork, int position)
{
	int	philo_nbr;

	philo_nbr = philo->table->philo_nbr;
	philo->first_fork = &fork[(position + 1) % philo_nbr];
	philo->second_fork = &fork[position];
	if (philo->id % 2 == 0)
	{
		philo->first_fork = &fork[position];
		philo->second_fork = &fork[(position + 1) % philo_nbr];
	}
}

static void	philo_init(t_table *table)
{
	int		i;
	t_philo	*philo;

	i = 0;
	while (i < table->philo_nbr)
	{
		philo = table->philos + i;
		philo->id = i + 1;
		philo->full = false;
		philo->meals_counter = 0;
		philo->table = table;
		pthread_mutex_init(&philo->philo_mutex, NULL);
		assign_fork(philo, table->forks, i);
		i++;
	}
}

int	data_init(t_table *table)
{
	int	i;

	i = 0;
	table->end_simulation = false;
	table->all_threads_ready = false;
	table->threads_running_nbr = 0;
	table->philos = (t_philo *)malloc(sizeof(t_philo) * table->philo_nbr);
	if (table->philos == NULL)
		return (error_print("philos malloc failed\n"));
	pthread_mutex_init(&table->table_mutex, NULL);
	pthread_mutex_init(&table->write_mutex, NULL);
	table->forks = (t_fork *)malloc(sizeof(t_fork) * table->philo_nbr);
	if (table->forks == NULL)
	{
		free(table->philos);
		return (error_print("forks malloc failed\n"));
	}
	while (i < table->philo_nbr)
	{
		pthread_mutex_init(&table->forks[i].fork, NULL);
		table->forks[i].fork_id = i;
		i++;
	}
	philo_init(table);
	return (0);
}
