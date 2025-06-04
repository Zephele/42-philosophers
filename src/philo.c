/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 11:15:14 by ratanaka          #+#    #+#             */
/*   Updated: 2025/06/04 12:47:09 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static int	errors_print(t_data *data);

static int	init_data(int argc, char *argv[], t_data *data)
{
	data->num_philos = ft_atoi(argv[1], data);
	data->num_forks = ft_atoi(argv[1], data);
	data->time_to_die = ft_atoi(argv[2], data);
	data->time_to_eat = ft_atoi(argv[3], data);
	data->time_to_sleep = ft_atoi(argv[4], data);
	if (argc == 6)
		data->notepme = ft_atoi(argv[5], data);
	if (data->notepme < 0 || data->atoierror == 1)
	{
		ft_printf("Error in the arguments\n");
		return (1);
	}
	if (argc < 6)
		data->notepme = -1;
	pthread_mutex_init(&data->print_mutex, NULL);
	data->someone_died = 0;
	pthread_mutex_init(&data->death_mutex, NULL);
	data->philosophers_satisfied = 0;
	pthread_mutex_init(&data->satisfied_mutex, NULL);
	data->simulation_ended = 0;
	return (0);
}

static void	init_philos(t_data *data, t_philos *philos)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		philos[i].data = data;
		philos[i].eating = 0;
		philos[i].sleeping = 0;
		philos[i].thinking = 1;
		philos[i].died = 0;
		philos[i].id = i + 1;
		philos[i].meals_eaten = 0;
		philos[i].last_meal_time = data->start_time;
		pthread_mutex_init(&philos[i].meal_mutex, NULL);
		i++;
	}
}

static int	alloc_data_philos(t_data **data, t_philos **philos,
		int argc, char *argv[])
{
	*data = (t_data *)malloc(sizeof(t_data));
	if (!data)
	{
		ft_printf("Error data alocation\n");
		return (-1);
	}
	if (init_data(argc, argv, *data))
		return (-1);
	if (errors_print(*data))
	{
		free(*data);
		return (-1);
	}
	init_start_time(*data);
	*philos = (t_philos *)malloc(sizeof(t_philos) * (*data)->num_philos);
	if (!*philos)
	{
		ft_printf("Error philo alocation\n");
		free(*data);
		return (-1);
	}
	init_philos(*data, *philos);
	(*data)->philos = *philos;
	return (0);
}

static int	errors_print(t_data *data)
{
	if (data->num_forks < 0 || data->time_to_die < 0 || data->time_to_eat < 0
		|| data->time_to_sleep < 0 || data->num_philos < 1)
	{
		ft_printf("Error in the arguments\n");
		return (1);
	}
	if (data->notepme == 0)
		return (1);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_data		*data;
	t_philos	*philos;
	int			i;

	i = -1;
	data = NULL;
	philos = NULL;
	if (argc != 5 && argc != 6)
	{
		ft_printf("SyntaxError\n");
		return (-1);
	}
	if (alloc_data_philos(&data, &philos, argc, argv) == -1)
		return (-1);
	thread_create(data, philos);
	while (++i < data->num_philos)
		pthread_mutex_destroy(&philos[i].meal_mutex);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->death_mutex);
	pthread_mutex_destroy(&data->satisfied_mutex);
	free(data->forks);
	free(philos);
	free(data);
	return (0);
}
