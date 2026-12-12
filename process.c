/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:52:42 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 12:12:24 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

void	ft_print_action(t_coder *coder, t_simulation *sim, char *action)
{
	pthread_mutex_lock(&sim->print_mutex);
	if (ft_is_running(sim))
		printf("%lld %d %s\n",
			ft_get_time_ms() - sim->start_time, coder->id, action);
	pthread_mutex_unlock(&sim->print_mutex);
}

static int	ft_compile(t_coder *coder, t_simulation *sim)
{
	pthread_mutex_lock(&sim->state_mutex);
	coder->is_compiling = 1;
	coder->last_compile_start = ft_get_time_ms() - sim->start_time;
	pthread_mutex_unlock(&sim->state_mutex);
	ft_print_action(coder, sim, "is compiling");
	usleep(sim->config.time_to_compile * 1000);
	pthread_mutex_lock(&sim->state_mutex);
	coder->compile_count++;
	coder->is_compiling = 0;
	pthread_mutex_unlock(&sim->state_mutex);
	return (1);
}

void	ft_debug(t_coder *coder, t_simulation *sim)
{
	ft_print_action(coder, sim, "is debugging");
	usleep(sim->config.time_to_debug * 1000);
}

void	ft_refactor(t_coder *coder, t_simulation *sim)
{
	ft_print_action(coder, sim, "is refactoring");
	usleep(sim->config.time_to_refactor * 1000);
}

void	*ft_coder_routine(void *args)
{
	t_thread_data	*data;
	t_coder			*coder;
	t_simulation	*sim;

	data = (t_thread_data *)args;
	coder = data->coder;
	sim = data->simulation;
	while (ft_is_running(sim))
	{
		if (!ft_request_dongles(coder, sim))
			break ;
		if (!ft_compile(coder, sim))
			return (NULL);
		ft_release_dongles(coder, sim);
		ft_debug(coder, sim);
		ft_refactor(coder, sim);
		if (coder->compile_count >= sim->config.number_of_compiles_required)
		{
			ft_mark_finished(sim);
			break ;
		}
	}
	return (NULL);
}
