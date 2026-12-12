/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:24:56 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 09:58:55 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	ft_monitor_up_thread(t_simulation *sim)
{
	pthread_mutex_unlock(&sim->state_mutex);
	pthread_mutex_lock(&sim->resource_mutex);
	pthread_cond_broadcast(&sim->resource_cond);
	pthread_mutex_unlock(&sim->resource_mutex);
}

void	ft_set_timeout(struct timespec *timeout, long long remaining)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	timeout->tv_sec = tv.tv_sec + remaining / 1000;
	timeout->tv_nsec = (tv.tv_usec * 1000)
		+ ((remaining % 1000) * 1000000);
	timeout->tv_sec += timeout->tv_nsec / 1000000000;
	timeout->tv_nsec %= 1000000000;
}
