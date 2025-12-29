/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_action.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 15:00:41 by gbode             #+#    #+#             */
/*   Updated: 2025/10/31 15:00:42 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	think(t_philo *philo)
{
	safe_print(philo, "is thinking");
	usleep(1000);
}

void	eat(t_philo *philo)
{
	long long	meal_start;

	safe_print(philo, "is eating");
	meal_start = get_current_time_ms();
	pthread_mutex_lock(&philo->philo_mutex);
	philo->last_meal_time = meal_start;
	pthread_mutex_unlock(&philo->philo_mutex);
	better_sleep_ms(philo, philo->shared_rules->time_to_eat);
	if (!check_stop(philo))
	{
		pthread_mutex_lock(&philo->philo_mutex);
		philo->eat_count++;
		pthread_mutex_unlock(&philo->philo_mutex);
	}
}

void	sleep_philo(t_philo *philo)
{
	safe_print(philo, "is sleeping");
	better_sleep_ms(philo, philo->shared_rules->time_to_sleep);
}

void	return_forks(t_philo *philo)
{
	if (philo->has_left_fork)
	{
		pthread_mutex_unlock(&philo->shared_rules->forks[philo->left_fork_id]);
		philo->has_left_fork = 0;
	}
	if (philo->has_right_fork)
	{
		pthread_mutex_unlock(&philo->shared_rules->forks[philo->right_fork_id]);
		philo->has_right_fork = 0;
	}
}

int	all_ate_enough(t_data *data)
{
	int	i;
	int	count;

	i = 0;
	while (i < data->number_of_philosophers)
	{
		pthread_mutex_lock(&data->philosophers[i].philo_mutex);
		count = data->philosophers[i].eat_count;
		pthread_mutex_unlock(&data->philosophers[i].philo_mutex);
		if (count < data->number_of_times_each_must_eat)
			return (0);
		i++;
	}
	return (1);
}
