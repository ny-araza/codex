/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ressource_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 09:05:09 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 09:46:12 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	ft_release_dongles(t_coder *coder, t_simulation *sim)
{
	long long	now;

	pthread_mutex_lock(&sim->resource_mutex);
	now = ft_get_time_ms();
	coder->left_dongle->available = 1;
	coder->right_dongle->available = 1;
	coder->left_dongle->available_at = now + sim->config.dongle_cooldown;
	coder->right_dongle->available_at = now + sim->config.dongle_cooldown;
	pthread_cond_broadcast(&sim->resource_cond);
	pthread_mutex_unlock(&sim->resource_mutex);
}

void	ft_wait_cooldown(t_simulation *sim, long long available_at)
{
	struct timespec	ts;

	ts.tv_sec = available_at / 1000;
	ts.tv_nsec = (available_at % 1000) * 1000000;
	pthread_cond_timedwait(&sim->resource_cond, &sim->resource_mutex, &ts);
}

int	ft_taken_dongle(t_coder *coder, t_simulation *sim)
{
	if (ft_can_take_dongles(coder, ft_get_time_ms()))
	{
		ft_heap_remove(&sim->heap, coder);
		pthread_cond_broadcast(&sim->resource_cond);
		coder->left_dongle->available = 0;
		coder->right_dongle->available = 0;
		ft_print_action(coder, sim, "has taken a dongle");
		ft_print_action(coder, sim, "has taken a dongle");
		pthread_mutex_unlock(&sim->resource_mutex);
		return (1);
	}
	return (0);
}

int	ft_share_dongle(t_coder *a, t_coder *b)
{
	return (a->left_dongle == b->left_dongle
		||a->left_dongle == b->right_dongle
		||a->right_dongle == b->right_dongle
		||a->right_dongle == b->left_dongle
	);
}

int	ft_taken_dongle_priority(t_simulation *sim, t_coder *coder)
{
	while (sim->simulation_running)
	{
		if (sim->config.number_of_coders != 1
			&& ft_is_my_turn(coder, ft_get_time_ms(), sim))
		{
			if (ft_taken_dongle(coder, sim))
				return (1);
			if (ft_cooldown_end(coder, ft_get_time_ms())
				&& coder->left_dongle->available
				&& coder->right_dongle->available)
			{
				ft_wait_cooldown(sim, ft_cooldown_end(coder, ft_get_time_ms()));
				continue ;
			}
		}
		else if (sim->config.number_of_coders == 1)
		{
			ft_print_action(coder, sim, "has taken a dongle");
			pthread_mutex_unlock(&sim->resource_mutex);
			return (0);
		}
		pthread_cond_wait(&sim->resource_cond, &sim->resource_mutex);
	}
	return (0);
}
