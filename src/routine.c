/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 09:54:45 by ratanaka          #+#    #+#             */
/*   Updated: 2025/08/27 18:02:52 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

void	philo_move_print(t_philos *fil)
{
	long	time;

	pthread_mutex_lock(&fil->data->print_mutex);
	time = relative_time(fil->data);
	if (fil->taken_a_fork == 1)
		ft_printf("%u %d has taken a fork\n", time, fil->id);
	else if (fil->eating == 1)
		ft_printf("%u %d is eating\n", time, fil->id);
	else if (fil->sleeping == 1)
		ft_printf("%u %d is sleeping\n", time, fil->id);
	else if (fil->thinking == 1)
		ft_printf("%u %d is thinking\n", time, fil->id);
	else if (fil->died == 1)
		ft_printf("%u %d died\n", time, fil->id);
	pthread_mutex_unlock(&fil->data->print_mutex);
}

static void	*philo_routine(void *arg)
{
	t_philos	*fil;

	fil = (t_philos *)arg;
	if (fil->id % 2 == 0)
		usleep(5000);
	while (!fil->data->someone_died && !fil->data->simulation_ended)
	{
		if (changes_die(fil) || (fil->data->notepme != -1
				&& fil->meals_eaten >= fil->data->notepme))
			break ;
		taken_fork_eat(fil);
		if (fil->data->num_philos == 1 || changes_die(fil)
			|| (fil->data->notepme != -1
				&& fil->meals_eaten >= fil->data->notepme))
			break ;
		philo_sleep(fil);
		if (changes_die(fil) || (fil->data->notepme != -1
				&& fil->meals_eaten >= fil->data->notepme))
			break ;
		philo_think(fil);
	}
	return (NULL);
}

static void	monitor_create(t_data *data, pthread_t	*monitor_thread)
{
	pthread_create(monitor_thread, NULL, monitor, data);
}

static void	forks_create(t_data *data, pthread_t *threads,
		t_philos *philos, pthread_t	*monitor_thread)
{
	int	i;

	i = -1;
	while (i++ < data->num_forks - 1)
		pthread_mutex_init(&data->forks[i], NULL);
	i = 0;
	while (i < data->num_philos)
	{
		pthread_create(&threads[i], NULL, philo_routine, &philos[i]);
		i++;
	}
	monitor_create(data, monitor_thread);
	pthread_join(*monitor_thread, NULL);
	i = 0;
	while (i < data->num_philos)
	{
		pthread_join(threads[i], NULL);
		i++;
	}
	i = 0;
	while (i < data->num_forks)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
}

void	thread_create(t_data *data, t_philos *philos)
{
	pthread_t		*threads;
	pthread_t		monitor_thread;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_forks);
	if (!data->forks)
	{
		ft_printf("Error\n Fail to malloc Forks\n");
		return ;
	}
	threads = malloc(sizeof(pthread_t) * data->num_philos);
	if (!threads)
	{
		ft_printf("Error\n Fail to malloc Threads\n");
		return ;
	}
	forks_create(data, threads, philos, &monitor_thread);
	free(threads);
}
