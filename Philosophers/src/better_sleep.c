/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   better_sleep.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 13:51:03 by gbode             #+#    #+#             */
/*   Updated: 2025/11/07 13:51:04 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	better_sleep_ms(t_philo *philo, long long ms)
{
	long long	start;
	long long	elapsed;
	long long	remain;

	start = get_current_time_ms();
	while (1)
	{
		if (check_stop(philo))
			break ;
		elapsed = get_current_time_ms() - start;
		if (elapsed >= ms)
			break ;
		remain = ms - elapsed;
		if (remain > 10)
			usleep(1000);
		else if (remain > 2)
			usleep(500);
		else
			usleep(200);
	}
}
