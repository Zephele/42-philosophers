/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 12:47:54 by ratanaka          #+#    #+#             */
/*   Updated: 2025/08/27 14:42:56 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static int	check_philosopher_death(t_philos *fil, long time_since_last_meal)
{
	int	died;

	died = 0;
	if (fil->data->notepme != -1 && fil->meals_eaten >= fil->data->notepme)
		return (0);
	if (time_since_last_meal > fil->data->time_to_die)
	{
		pthread_mutex_lock(&fil->data->death_mutex);
		if (!fil->data->someone_died)
		{
			fil->data->someone_died = 1;
			pthread_mutex_lock(&fil->data->print_mutex);
			ft_printf("%u %d died\n", relative_time(fil->data), fil->id);
			pthread_mutex_unlock(&fil->data->print_mutex);
		}
		pthread_mutex_unlock(&fil->data->death_mutex);
		died = 1;
	}
	return (died);
}

static int	simulation_ended(t_data *data)
{
	pthread_mutex_lock(&data->satisfied_mutex);
	if (data->philosophers_satisfied == data->num_philos)
	{
		data->simulation_ended = 1;
		pthread_mutex_unlock(&data->satisfied_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->satisfied_mutex);
	return (0);
}

void	*monitor(void *arg)
{
	t_data			*data;
	t_philos		*fil;
	long			time_since_last_meal;
	int				i;

	data = (t_data *)arg;
	fil = NULL;
	while (1)
	{
		i = 0;
		while (i < data->num_philos)
		{
			fil = &data->philos[i];
			pthread_mutex_lock(&fil->meal_mutex);
			time_since_last_meal = get_current_time() - fil->last_meal_time;
			pthread_mutex_unlock(&fil->meal_mutex);
			if (check_philosopher_death(fil, time_since_last_meal))
				return (NULL);
			i++;
		}
		if (data->notepme != -1 && simulation_ended(data))
			return (NULL);
		usleep(1);
	}
	return (NULL);
}
