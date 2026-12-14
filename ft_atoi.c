/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 15:12:38 by ny-araza          #+#    #+#             */
/*   Updated: 2026/02/04 13:54:59 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	ft_result(int number, int count)
{
	if (count > 1)
		return (-1);
	else
		return (number);
}

static void	ft_detect_error( const char s, int *sign, int *count)
{
	if (s == '-' && *count == 0)
	{
		*sign = *sign * -1;
		*count = *count + 1;
	}
	else
		*count = *count + 1;
}

int	ft_atoi(const char *nptr)
{
	int	sign;
	int	i;
	int	number;
	int	count;

	sign = 1;
	count = 0;
	i = 0;
	number = 0;
	if (!nptr)
		return (0);
	while (nptr[i] != '\0')
	{
	    if (nptr[i] == 32 || (nptr[i] >= 7 && nptr[i] <= 13))
			return (-1);
	    else if (nptr[i] == '-' || nptr[i] == '+')
			ft_detect_error(nptr[i], &sign, &count);
	    else if (nptr[i] >= 48 && nptr[i] <= 57)
		    number = number * 10 + (nptr[i] - 48);
		else
		    return (-1);
		i++;
	}
	if (sign < 0)
	    return (-1);
	return (ft_result(number, count) * sign);
}