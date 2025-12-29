/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 15:05:47 by gbode             #+#    #+#             */
/*   Updated: 2025/11/04 15:05:49 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_stop(t_philo *philo)
{
	int	should_stop;

	pthread_mutex_lock(&philo->shared_rules->stop_mutex);
	should_stop = philo->shared_rules->end_simulation;
	pthread_mutex_unlock(&philo->shared_rules->stop_mutex);
	return (should_stop);
}

long long	get_current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

int	handle_death(t_data *data, int philo_id, long long timestamp)
{
	pthread_mutex_lock(&data->stop_mutex);
	if (!data->end_simulation)
		data->end_simulation = 1;
	pthread_mutex_unlock(&data->stop_mutex);
	pthread_mutex_lock(&data->print_mutex);
	printf("%lld %d died\n", timestamp, philo_id + 1);
	pthread_mutex_unlock(&data->print_mutex);
	return (1);
}
