/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 14:26:47 by ratanaka          #+#    #+#             */
/*   Updated: 2025/08/27 17:52:18 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

void	change_status(t_philos *fil, int taken_fork,
	int eating, int sleeping)
{
	fil->taken_a_fork = taken_fork;
	fil->eating = eating;
	fil->sleeping = sleeping;
	if (taken_fork == 0 && eating == 0 && sleeping == 0)
		fil->thinking = 1;
	else
		fil->thinking = 0;
}

void	philo_eat(t_philos *fil)
{
	pthread_mutex_lock(&fil->meal_mutex);
	fil->last_meal_time = get_current_time();
	pthread_mutex_unlock(&fil->meal_mutex);
	change_status(fil, 0, 1, 0);
	philo_move_print(fil);
	pthread_mutex_lock(&fil->meal_mutex);
	fil->last_meal_time = get_current_time();
	fil->meals_eaten++;
	if (fil->meals_eaten == fil->data->notepme)
	{
		pthread_mutex_lock(&fil->data->satisfied_mutex);
		fil->data->philosophers_satisfied++;
		pthread_mutex_unlock(&fil->data->satisfied_mutex);
	}
	pthread_mutex_unlock(&fil->meal_mutex);
	smart_sleep(fil->data, fil->data->time_to_eat);
}

void	philo_sleep(t_philos *fil)
{
	change_status(fil, 0, 0, 1);
	philo_move_print(fil);
	smart_sleep(fil->data, fil->data->time_to_sleep);
}

void	philo_think(t_philos *fil)
{
	change_status(fil, 0, 0, 0);
	philo_move_print(fil);
	usleep(500);
}
