/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   resource.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:01:09 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 10:01:39 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>

int	ft_is_my_turn(t_coder *coder, long long now, t_simulation *sim)
{
	int		i;
	t_coder	*other;

	i = 0;
	while (i < sim->heap.size)
	{
		other = sim->heap.coders[i];
		if (other != coder
			&& ft_share_dongle(coder, other)
			&& ft_has_higher_priority(&sim->heap, other, coder)
			&& ft_can_take_dongles(other, now))
			return (0);
		i++;
	}
	return (1);
}

int	ft_can_take_dongles(t_coder *coder, long long now)
{
	if (!coder->left_dongle->available)
		return (0);
	if (!coder->right_dongle->available)
		return (0);
	if (coder->left_dongle->available_at > now)
		return (0);
	if (coder->right_dongle->available_at > now)
		return (0);
	return (1);
}

long long	ft_cooldown_end(t_coder *c, long long now)
{
	long long	wake;

	wake = c->left_dongle->available_at;
	if (c->right_dongle->available_at > wake)
		wake = c->right_dongle->available_at;
	if (wake <= now)
		return (0);
	return (wake);
}

int	push_heap_coder(t_coder *coder, t_simulation *sim)
{
	pthread_mutex_lock(&sim->resource_mutex);
	coder->request_time = ft_get_time_ms();
	coder->deadline = coder->last_compile_start + sim->config.time_to_burnout;
	if (!ft_heap_push(&sim->heap, coder))
	{
		pthread_mutex_unlock(&sim->resource_mutex);
		return (0);
	}
	pthread_cond_broadcast(&sim->resource_cond);
	return (1);
}

int	ft_request_dongles(t_coder *coder, t_simulation *sim)
{
	if (!push_heap_coder(coder, sim))
		return (0);
	if (ft_taken_dongle_priority(sim, coder))
		return (1);
	pthread_mutex_unlock(&sim->resource_mutex);
	return (0);
}
