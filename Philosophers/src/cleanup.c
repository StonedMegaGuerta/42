/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 15:18:27 by gbode             #+#    #+#             */
/*   Updated: 2025/10/29 15:18:29 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

void	cleanup(t_data *data, t_philo *philos, int forks_init, int philos_init)
{
	int	i;

	i = 0;
	while (i < forks_init)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	if (data->forks != NULL)
		free(data->forks);
	i = 0;
	while (i < philos_init)
	{
		pthread_mutex_destroy(&philos[i].philo_mutex);
		i++;
	}
	if (philos != NULL)
		free(philos);
	pthread_mutex_destroy(&data->waiter);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->stop_mutex);
}
