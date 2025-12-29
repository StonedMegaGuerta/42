/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 14:05:08 by gbode             #+#    #+#             */
/*   Updated: 2025/10/29 14:05:09 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t	ft_strlen(const char *s)
{
	unsigned int	j;

	j = 0;
	while (s[j] != '\0')
		j++;
	return (j);
}

int	ft_isdigit(int i)
{
	if (i > 47 && i < 58)
		return (1);
	else
		return (0);
}
