/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 15:19:46 by gbode             #+#    #+#             */
/*   Updated: 2025/10/29 15:19:47 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_simulation(t_data *data)
{
	data->end_simulation = 0;
	if (pthread_mutex_init(&data->print_mutex, NULL))
		return (0);
	if (pthread_mutex_init(&data->stop_mutex, NULL))
		return (pthread_mutex_destroy(&data->print_mutex), 0);
	if (pthread_mutex_init(&data->waiter, NULL))
	{
		pthread_mutex_destroy(&data->print_mutex);
		pthread_mutex_destroy(&data->stop_mutex);
		return (0);
	}
	if (!init_forks(data))
		return (cleanup(data, NULL, 0, 0), 0);
	if (!init_philosophers(data))
		return (cleanup(data, data->philosophers, 
				data->number_of_philosophers, 0), 0);
	return (1);
}

int	init_forks(t_data *data)
{
	int	i;
	int	j;

	data->forks = 
		malloc(sizeof(pthread_mutex_t) * data->number_of_philosophers);
	if (!data->forks)
		return (0);
	i = 0;
	while (i < data->number_of_philosophers)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
		{
			j = 0;
			while (j < i)
				pthread_mutex_destroy(&data->forks[j++]);
			free(data->forks);
			data->forks = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

int	init_philosophers(t_data *data)
{
	int		i;
	int		j;

	i = 0;
	data->philosophers = malloc(sizeof(t_philo) * data->number_of_philosophers);
	if (!data->philosophers)
		return (0);
	i = 0;
	while (i < data->number_of_philosophers)
	{
		data->philosophers[i].id = i;
		data->philosophers[i].left_fork_id = i;
		data->philosophers[i].right_fork_id = (i + 1) 
			% data->number_of_philosophers;
		data->philosophers[i].shared_rules = data;
		data->philosophers[i].last_meal_time = 0;
		data->philosophers[i].eat_count = 0;
		data->philosophers[i].has_left_fork = 0;
		data->philosophers[i].has_right_fork = 0;
		if (pthread_mutex_init(&data->philosophers[i].philo_mutex, NULL))
		{
			j = 0;
			while (j < i)
				pthread_mutex_destroy(&data->philosophers[j++].philo_mutex);
			free(data->philosophers);
			data->philosophers = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}
