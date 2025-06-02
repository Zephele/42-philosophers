/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 10:14:45 by ratanaka          #+#    #+#             */
/*   Updated: 2025/06/02 10:31:04 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static void	pick_forks(t_philos *fil, int left_fork, int right_fork);

void	taken_fork_eat(t_philos *fil)
{
	pthread_mutex_t	*forks;
	int				left_fork;
	int				right_fork;

	forks = fil->data->forks;
	left_fork = fil->id - 1;
	right_fork = fil->id % fil->data->num_philos;
	if (fil->data->num_philos == 1)
	{
		pthread_mutex_lock(&forks[left_fork]);
		philo_move_print(fil);
		smart_sleep(fil->data, fil->data->time_to_die);
		pthread_mutex_unlock(&forks[left_fork]);
		return ;
	}
	pick_forks(fil, left_fork, right_fork);
	philo_eat(fil);
	pthread_mutex_unlock(&forks[left_fork]);
	pthread_mutex_unlock(&forks[right_fork]);
}

static void	pick_forks(t_philos *fil, int left_fork, int right_fork)
{
	pthread_mutex_lock(&fil->data->forks[left_fork]);
	if (changes_die(fil))
	{
		pthread_mutex_unlock(&fil->data->forks[left_fork]);
		return ;
	}
	pthread_mutex_lock(&fil->data->forks[right_fork]);
	if (changes_die(fil))
	{
		pthread_mutex_unlock(&fil->data->forks[left_fork]);
		pthread_mutex_unlock(&fil->data->forks[right_fork]);
		return ;
	}
	change_status(fil, 1, 0, 0);
	philo_move_print(fil);
}
