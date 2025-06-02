/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 11:47:45 by ratanaka          #+#    #+#             */
/*   Updated: 2025/06/02 11:48:18 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

int	changes_die(t_philos *fil)
{
	int	died;

	pthread_mutex_lock(&fil->data->death_mutex);
	died = fil->data->someone_died;
	pthread_mutex_unlock(&fil->data->death_mutex);
	return (died);
}

void	changes(t_data *data, t_philos *fil)
{
	change_status(fil, 0, 0, 0);
	fil->thinking = 0;
	fil->died = 1;
	pthread_mutex_lock(&data->death_mutex);
	data->someone_died = 1;
	pthread_mutex_unlock(&data->death_mutex);
	philo_move_print(fil);
}

void	smart_sleep(t_data *data, long duration)
{
	long	start;

	start = get_current_time();
	while (get_current_time() - start < duration)
	{
		usleep(100);
		pthread_mutex_lock(&data->death_mutex);
		if (data->someone_died)
		{
			pthread_mutex_unlock(&data->death_mutex);
			break ;
		}
		pthread_mutex_unlock(&data->death_mutex);
	}
}
