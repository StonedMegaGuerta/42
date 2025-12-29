/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 14:47:21 by gbode             #+#    #+#             */
/*   Updated: 2025/10/28 14:47:23 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

int	parse_and_validate_main(int argc, char **argv, t_data *init_data)
{
	if (!check_format(argc, argv))
		return (error_message("Wrong input format\n"), 0);
	if (!init_philos(argc, argv, init_data))
		return (error_message("Struct init failed\n"), 0);
	return (1);
}

//check argv input (is digit?)
int	check_format(int argc, char **argv)
{
	int		i;
	int		j;

	j = argc - 1;
	while (j > 0)
	{
		i = 0;
		while (argv[j][i] != '\0')
		{
			if (!ft_isdigit(argv[j][i]))
				return (0);
			i++;
		}
		j--;
	}
	return (1);
}

//convert argv to int and store in philo struct
int	init_philos(int argc, char **argv, t_data *init_data)
{
	init_data->number_of_philosophers = ft_atoi(argv[1]);
	init_data->time_to_die = ft_atoi(argv[2]);
	init_data->time_to_eat = ft_atoi(argv[3]);
	init_data->time_to_sleep = ft_atoi(argv[4]);
	if (argc == 6)
		init_data->number_of_times_each_must_eat = ft_atoi(argv[5]);
	else
		init_data->number_of_times_each_must_eat = -1;
	if (init_data->number_of_philosophers == 0)
		return (error_message("0 philosophers cannot sit at a table\n"), 0);
	if (init_data->time_to_die == 0)
		return (error_message("They're already dead :(\n"), 0);
	if (init_data->time_to_eat == 0)
		return (error_message("Nobody can eat that fast! Make it > 0\n"), 0);
	return (1);
}
