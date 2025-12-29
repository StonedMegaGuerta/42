/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 15:55:57 by gbode             #+#    #+#             */
/*   Updated: 2025/10/30 15:55:59 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philosopher_routine(void *arg)
{
	t_philo		*philo;
	int			first_iteration;

	first_iteration = 1;
	philo = (t_philo *)arg;
	if (philo->shared_rules->number_of_philosophers == 1)
	{
		think(philo);
		pthread_mutex_lock(&philo->shared_rules->forks[philo->left_fork_id]);
		safe_print(philo, "has taken fork");
		pthread_mutex_unlock(&philo->shared_rules->forks[philo->left_fork_id]);
		while (!check_stop(philo))
			usleep(1000);
		return (NULL);
	}
	routine_loop(philo, first_iteration);
	return (NULL);
}

void	routine_loop(t_philo *philo, int first_iteration)
{
	while (1)
	{
		if (check_stop(philo))
			break ;
		if (!first_iteration || philo->id % 2 == 1)
			think(philo);
		if (check_stop(philo))
			break ;
		take_forks(philo);
		if (check_stop(philo))
		{
			return_forks(philo);
			break ;
		}
		eat(philo);
		return_forks(philo);
		if (check_stop(philo))
			break ;
		sleep_philo(philo);
		first_iteration = 0;
	}
}

void	*monitor_routine(void *arg)
{
	t_data		*data;

	data = (t_data *)arg;
	while (1)
	{
		if (check_death(data))
			break ;
		if (data->number_of_times_each_must_eat > 0)
		{
			if (all_ate_enough(data))
			{
				pthread_mutex_lock(&data->stop_mutex);
				data->end_simulation = 1;
				pthread_mutex_unlock(&data->stop_mutex);
				break ;
			}
		}
		usleep(500);
	}
	return (NULL);
}

int	check_death(t_data *data)
{
	int			i;
	long long	time_of_day;
	long long	timestamp;
	long long	last_meal;

	time_of_day = get_current_time_ms();
	timestamp = time_of_day - data->simulation_start_time;
	i = 0;
	while (i < data->number_of_philosophers)
	{
		pthread_mutex_lock(&data->philosophers[i].philo_mutex);
		last_meal = data->philosophers[i].last_meal_time;
		pthread_mutex_unlock(&data->philosophers[i].philo_mutex);
		if (((time_of_day - last_meal) >= data->time_to_die))
		{
			handle_death(data, data->philosophers[i].id, timestamp);
			return (1);
		}
		i++;
	}
	return (0);
}

int	start_simulation(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers)
	{
		if (pthread_create(&data->philosophers[i].thread, 
				NULL, philosopher_routine, &data->philosophers[i]))
		{
			cleanup(data, data->philosophers, 
				data->number_of_philosophers, data->number_of_philosophers);
			return (0);
		}
		i++;
	}
	data->simulation_start_time = get_current_time_ms();
	i = 0;
	while (i < data->number_of_philosophers)
	{
		pthread_mutex_lock(&data->philosophers[i].philo_mutex);
		data->philosophers[i].last_meal_time = data->simulation_start_time;
		pthread_mutex_unlock(&data->philosophers[i].philo_mutex);
		i++;
	}
	if (pthread_create(&data->monitor_thread, NULL, monitor_routine, data))
		return (0);
	i = 0;
	while (i < data->number_of_philosophers)
		pthread_join(data->philosophers[i++].thread, NULL);
	pthread_join(data->monitor_thread, NULL);
	return (1);
}
