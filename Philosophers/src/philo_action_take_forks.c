/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_action_take_forks.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 15:29:38 by gbode             #+#    #+#             */
/*   Updated: 2025/11/04 15:29:40 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	take_forks(t_philo *philo)
{
	if (check_stop(philo))
		return ;
	if ((philo->id % 2) == 1)
		usleep(100);
	pthread_mutex_lock(&philo->shared_rules->waiter);
	if (!lock_two_forks(philo))
	{
		pthread_mutex_unlock(&philo->shared_rules->waiter);
		return ;
	}
	pthread_mutex_unlock(&philo->shared_rules->waiter);
}

int	lock_two_forks(t_philo *philo)
{
	t_order	order;

	order = order_forks(philo->left_fork_id, philo->right_fork_id);
	pthread_mutex_lock(&philo->shared_rules->forks[order.first]);
	if (order.first == philo->left_fork_id)
		philo->has_left_fork = 1;
	else
		philo->has_right_fork = 1;
	safe_print(philo, "has taken fork");
	if (check_stop(philo))
	{
		pthread_mutex_unlock(&philo->shared_rules->forks[order.first]);
		if (order.first == philo->left_fork_id)
			philo->has_left_fork = 0;
		else
			philo->has_right_fork = 0;
		return (0);
	}
	pthread_mutex_lock(&philo->shared_rules->forks[order.second]);
	if (order.second == philo->left_fork_id) 
		philo->has_left_fork = 1;
	else
		philo->has_right_fork = 1;
	safe_print(philo, "has taken fork");
	return (1);
}

t_order	order_forks(int left, int right)
{
	t_order	order;

	if (left < right)
	{
		order.first = left;
		order.second = right;
	}
	else
	{
		order.first = right;
		order.second = left;
	}
	return (order);
}

void	print_fork_taken(t_philo *philo)
{
	safe_print(philo, "has taken fork");
}
