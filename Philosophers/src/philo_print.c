/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_print.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 16:00:36 by gbode             #+#    #+#             */
/*   Updated: 2025/11/04 16:00:39 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_stopped(t_philo *philo)
{
	int	stop;

	pthread_mutex_lock(&philo->shared_rules->stop_mutex);
	stop = philo->shared_rules->end_simulation;
	pthread_mutex_unlock(&philo->shared_rules->stop_mutex);
	return (stop);
}

void	safe_print(t_philo *philo, const char *msg)
{
	long long	t;

	if (is_stopped(philo))
		return ;
	pthread_mutex_lock(&philo->shared_rules->print_mutex);
	if (!is_stopped(philo))
	{
		t = get_current_time_ms() - philo->shared_rules->simulation_start_time;
		printf("%lld %d %s\n", t, philo->id + 1, msg);
	}
	pthread_mutex_unlock(&philo->shared_rules->print_mutex);
}
