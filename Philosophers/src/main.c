/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:47:32 by gbode             #+#    #+#             */
/*   Updated: 2025/10/28 14:47:35 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 5 && argc != 6)
		return (1);
	if (!parse_and_validate_main(argc, argv, &data))
		return (1);
	if (!init_simulation(&data))
		return (1);
	if (!start_simulation(&data))
		return (1);
	cleanup(&data, data.philosophers, 
		data.number_of_philosophers, data.number_of_philosophers);
	return (0);
}
