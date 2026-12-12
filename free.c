/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:38:41 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/08 13:52:30 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	ft_stop_simulation(t_simulation *simulation)
{
	pthread_mutex_lock(&simulation->state_mutex);
	simulation->simulation_running = 0;
	pthread_cond_broadcast(&simulation->state_cond);
	pthread_mutex_unlock(&simulation->state_mutex);
	pthread_mutex_lock(&simulation->resource_mutex);
	pthread_cond_broadcast(&simulation->resource_cond);
	pthread_mutex_unlock(&simulation->resource_mutex);
}

int	ft_join_threads(t_simulation *simulation)
{
	int	i;
	int	error;

	error = 0;
	i = 0;
	while (i < simulation->created_coders)
	{
		if (pthread_join(simulation->coders[i].thread, NULL) != 0)
			error = 1;
		i++;
	}
	if (simulation->monitor_created)
	{
		if (pthread_join(simulation->monitor_thread, NULL) != 0)
			error = 1;
	}
	return (error);
}

void	ft_cleanup(t_simulation *simulation)
{
	if (!simulation)
		return ;
	ft_heap_destroy(&simulation->heap);
	free(simulation->coders);
	free(simulation->dongles);
	pthread_cond_destroy(&simulation->resource_cond);
	pthread_cond_destroy(&simulation->state_cond);
	pthread_mutex_destroy(&simulation->resource_mutex);
	pthread_mutex_destroy(&simulation->state_mutex);
	pthread_mutex_destroy(&simulation->print_mutex);
	simulation->coders = NULL;
	simulation->dongles = NULL;
}
