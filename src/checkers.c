/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checkers.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 11:11:26 by ratanaka          #+#    #+#             */
/*   Updated: 2025/06/05 11:38:31 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

int	errors_print(t_data *data)
{
	if (data->num_forks < 0 || data->time_to_die < 0 || data->time_to_eat < 0
		|| data->time_to_sleep < 0 || data->num_philos < 1)
	{
		ft_printf("Error in the arguments\n");
		return (1);
	}
	if (data->notepme == 0)
	{
		ft_printf("Error in the arguments\n");
		return (1);
	}
	return (0);
}

static int	ft_strlen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

static int	check_num(char *s)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if ((s[j] == '-' && (s[j + 1] >= '0' && s[j + 1] <= '9'))
		|| (s[j] >= '0' && s[j] <= '9'))
	{
		i++;
	j++;
		while (s[j])
		{
			if (s[j] >= '0' && s[j] <= '9')
				i++;
			j++;
		}
	}
	if (i == ft_strlen(s))
		return (0);
	return (-1);
}

int	check_args(int argc, char *argv[])
{
	int	i;

	i = 0;
	while (i < argc)
	{
		if (check_num(argv[i + 1]) == -1 || *argv[i + 1] == '\0')
			return (-1);
		i++;
	}
	return (0);
}
