/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ratanaka <ratanaka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 14:34:18 by ratanaka          #+#    #+#             */
/*   Updated: 2025/05/15 15:05:49 by ratanaka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

int	ft_atoi(const char *nptr)
{
	int	temp;
	int	negative;
	int	i;

	temp = 0;
	negative = 1;
	i = 0;
	while ((*nptr >= 9 && *nptr <= 13) || *nptr == ' ')
		nptr++;
	while (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			negative = -1;
		nptr ++;
		i++;
	}
	if (i > 1)
		return (0);
	while (*nptr != '\0' && (*nptr >= '0' && *nptr <= '9'))
	{
		temp = temp * 10 + (*nptr - '0');
		nptr++;
	}
	return (temp * negative);
}
