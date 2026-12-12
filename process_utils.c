/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:58:49 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 09:59:30 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

int	ft_is_running(t_simulation *sim)
{
	int	running;

	pthread_mutex_lock(&sim->state_mutex);
	running = sim->simulation_running;
	pthread_mutex_unlock(&sim->state_mutex);
	return (running);
}

void	ft_mark_finished(t_simulation *sim)
{
	pthread_mutex_lock(&sim->state_mutex);
	sim->finished_coders++;
	if (sim->finished_coders == sim->config.number_of_coders)
	{
		sim->simulation_running = 0;
		pthread_cond_broadcast(&sim->state_cond);
	}
	pthread_mutex_unlock(&sim->state_mutex);
}
