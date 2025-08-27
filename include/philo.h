/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 11:12:58 by ratanaka          #+#    #+#             */
/*   Updated: 2025/08/27 17:58:27 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include "../ft_printf/ft_printf.h"
# include <sys/time.h>
# include <stdlib.h>
# include <pthread.h>

typedef struct s_philos	t_philos;

typedef struct s_data
{
	int				num_philos;
	t_philos		*philos;
	int				num_forks;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				notepme;
	int				someone_died;
	long			start_time;
	pthread_mutex_t	death_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	*forks;
	int				philosophers_satisfied;
	pthread_mutex_t	satisfied_mutex;
	int				simulation_ended;
	int				atoierror;
}	t_data;

typedef struct s_philos
{
	int				taken_a_fork;
	int				eating;
	int				sleeping;
	int				thinking;
	int				died;
	int				id;
	int				meals_eaten;
	long			last_meal_time;
	pthread_mutex_t	meal_mutex;
	t_data			*data;
}	t_philos;

# define INT_MAX 2147483647

//UTILS

int				ft_atoi(const char *str, t_data *data);
void			thread_create(t_data *data, t_philos *philos);
void			philo_move_print(t_philos *fil);
unsigned int	relative_time(t_data *data);
void			init_start_time(t_data *data);
long			get_current_time(void);

//MOVES

void			philo_sleep(t_philos *fil);
void			philo_think(t_philos *fil);
void			taken_fork_eat(t_philos *fil);
void			change_status(t_philos *fil, int taken_fork,
					int eating, int sleeping);
void			*monitor(void *arg);
void			smart_sleep(t_data *data, long duration);
int				changes_die(t_philos *fil);
void			philo_eat(t_philos *fil);

//CHECKERS
int				errors_print(t_data *data);
int				check_args(int argc, char *argv[]);

#endif