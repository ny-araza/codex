/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 09:47:43 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 09:49:09 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long long	ft_get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)tv.tv_sec * 1000 + (long long)tv.tv_usec / 1000);
}

void	ft_smart_sleep(t_simulation *sim, long long duration_ms)
{
	long long	end;

	end = ft_get_time_ms() + duration_ms;
	while (ft_get_time_ms() < end)
	{
		if (!ft_is_running(sim))
			return ;
		usleep(500);
	}
}
