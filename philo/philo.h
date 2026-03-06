/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 16:40:44 by djang             #+#    #+#             */
/*   Updated: 2025/04/15 16:40:46 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

# include <limits.h>
# include <stdbool.h>
# define DEBUG 0 

typedef enum e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}	t_time_code;

typedef enum e_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FIRST_FORK,
	TAKE_SECOND_FORK,
	DIED,
}	t_philo_status;

typedef struct s_table	t_table;

typedef struct s_fork
{
	pthread_mutex_t	fork;
	int				fork_id;
}	t_fork;

typedef struct s_philo
{
	int				id;
	long			meals_counter;
	bool			full;
	long			last_meal_time;
	t_fork			*first_fork;
	t_fork			*second_fork;
	pthread_t		thread_id;
	pthread_mutex_t	philo_mutex;
	t_table			*table;
}	t_philo;

struct s_table
{
	long			philo_nbr;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			nbr_limit_meals;
	long			start_simulation;
	bool			end_simulation;
	bool			all_threads_ready;
	long			threads_running_nbr;
	pthread_t		monitor;
	pthread_mutex_t	table_mutex;
	pthread_mutex_t	write_mutex;
	t_fork			*forks;
	t_philo			*philos;
};

//dinner.c
int		dinner_start(t_table *table);
int		create_philo_threads(t_table *table);

//dinner2.c
void	thinking(t_philo *philo, bool pre_simulation);
void	*lone_philo(void *arg);
void	*dinner_simulation(void *data);

//getter_setter.c
void	set_bool(pthread_mutex_t *mutex, bool *dest, bool value);
bool	get_bool(pthread_mutex_t *mutex, bool *value);
void	set_long(pthread_mutex_t *mutex, long *dest, long value);
long	get_long(pthread_mutex_t *mutex, long *value);
bool	simulation_finished(t_table *table);

//init.c
int		data_init(t_table *table);

//monitoring.c
void	*monitor_dinner(void *data);

//parsing.c
int		parse_input(t_table *table, char **av);
int		ft_atol_safe(const char *str, long *result);

//sync_util.c
void	wait_all_threads(t_table *table);
bool	all_threads_running(pthread_mutex_t *mutex, \
	long *threads, long philo_nbr);
void	increase_long(pthread_mutex_t *mutex, long *value);
void	de_synchronize_philos(t_philo *philo);

//util.c
long	gettime(t_time_code time_code);
int		gettime_safe(t_time_code time_code, long *result);
void	precise_usleep(long usec, t_table *table);
void	clean(t_table *table);
int		error_print(const char *error);

//write.c
void	write_status(t_philo_status status, t_philo *philo, bool debug);

#endif
