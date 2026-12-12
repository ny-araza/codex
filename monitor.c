/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:17:31 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 09:58:32 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <sys/time.h>

long long	ft_get_next_deadline(t_simulation *simulation)
{
	long long	deadline;
	long long	next_deadline;
	int			i;

	next_deadline = -1;
	i = 0;
	while (i < simulation->config.number_of_coders)
	{
		if (simulation->coders[i].compile_count
			< simulation->config.number_of_compiles_required)
		{
			deadline = simulation->coders[i].last_compile_start
				+ simulation->config.time_to_burnout;
			if (next_deadline == -1 || deadline < next_deadline)
				next_deadline = deadline;
		}
		i++;
	}
	return (next_deadline);
}

int	ft_check_burnout(t_simulation *simulation, long long now)
{
	t_coder		*coder;
	long long	deadline;
	int			i;

	i = 0;
	while (i < simulation->config.number_of_coders)
	{
		coder = &simulation->coders[i];
		if (coder->compile_count
			< simulation->config.number_of_compiles_required)
		{
			deadline = coder->last_compile_start
				+ simulation->config.time_to_burnout;
			if (now >= deadline)
			{
				coder->is_burned_out = 1;
				simulation->simulation_running = 0;
				return (i);
			}
		}
		i++;
	}
	return (-1);
}

void	ft_handle_burnout(t_simulation *simulation,
		int burned_index, long long now)
{
	pthread_cond_broadcast(&simulation->state_cond);
	pthread_mutex_unlock(&simulation->state_mutex);
	pthread_mutex_lock(&simulation->print_mutex);
	printf("%lld %d burnout\n", now,
		simulation->coders[burned_index].id);
	pthread_mutex_unlock(&simulation->print_mutex);
	pthread_mutex_lock(&simulation->resource_mutex);
	pthread_cond_broadcast(&simulation->resource_cond);
	pthread_mutex_unlock(&simulation->resource_mutex);
}

int	ft_monitor_check(t_simulation *simulation, long long *now,
		struct timespec *timeout)
{
	long long	next_deadline;
	long long	remaining;
	int			burned_index;

	*now = ft_get_time_ms() - simulation->start_time;
	burned_index = ft_check_burnout(simulation, *now);
	if (burned_index >= 0)
		return (burned_index + 1);
	next_deadline = ft_get_next_deadline(simulation);
	if (next_deadline == -1)
		return (-1);
	remaining = next_deadline - *now;
	if (remaining < 0)
		remaining = 0;
	ft_set_timeout(timeout, remaining);
	return (0);
}

void	*ft_monitor(void *arg)
{
	t_simulation	*simulation;
	struct timespec	timeout;
	long long		now;

	simulation = (t_simulation *)arg;
	pthread_mutex_lock(&simulation->state_mutex);
	while (simulation->simulation_running)
	{
		if (ft_monitor_check(simulation, &now, &timeout) > 0)
		{
			ft_handle_burnout(simulation,
				ft_monitor_check(simulation, &now, &timeout) - 1, now);
			return (NULL);
		}
		if (ft_monitor_check(simulation, &now, &timeout) == -1)
		{
			pthread_cond_wait(&simulation->state_cond,
				&simulation->state_mutex);
			continue ;
		}
		pthread_cond_timedwait(&simulation->state_cond,
			&simulation->state_mutex, &timeout);
	}
	ft_monitor_up_thread(simulation);
	return (NULL);
}
