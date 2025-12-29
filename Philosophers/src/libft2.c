/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 14:07:01 by gbode             #+#    #+#             */
/*   Updated: 2025/10/29 14:07:04 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_parse_digits(const char *s);
static int	ft_sign(const char *nptr, int *sign);

int	ft_atoi(const char *nptr)
{
	int	sign;
	int	index;
	int	value;

	index = ft_sign(nptr, &sign);
	value = ft_parse_digits(nptr + index);
	return (sign * value);
}

static int	ft_sign(const char *nptr, int *sign)
{
	int	i;

	i = 0;
	while (nptr[i] != '\0' && ((nptr[i] >= 9 && nptr[i] <= 13) 
			|| nptr[i] == 32))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			*sign = -1;
		else
			*sign = +1;
		i++;
	}
	else
		*sign = +1;
	return (i);
}

static int	ft_parse_digits(const char *s)
{
	int	result;

	result = 0;
	while (*s >= '0' && *s <= '9')
	{
		result = result * 10 + (*s - '0');
		s++;
	}
	return (result);
}
