/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:18:07 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/08 21:56:45 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void	ft_init_sim_state(t_simulation *sim, t_config config)
{
	memset(sim, 0, sizeof(t_simulation));
	sim->config = config;
	sim->simulation_running = 1;
	sim->finished_coders = 0;
	sim->start_time = 0;
}

static void	ft_init_coder_states(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		sim->coders[i].compile_count = 0;
		sim->coders[i].is_compiling = 0;
		sim->coders[i].is_burned_out = 0;
		sim->coders[i].last_compile_start = 0;
		sim->coders[i].deadline = sim->config.time_to_burnout;
		sim->coders[i].request_time = 0;
		i++;
	}
}

static int	ft_setup_simulation(t_simulation *sim, t_config config)
{
	ft_init_sim_state(sim, config);
	if (!ft_init_sync(sim))
		return (0);
	if (!ft_init_coders(sim))
		return (0);
	if (!ft_init_dongles(sim))
		return (0);
	ft_link_dongles(sim);
	if (!ft_heap_init(&sim->heap, config.number_of_coders, config.scheduler))
		return (0);
	ft_init_coder_states(sim);
	return (1);
}

int	ft_start_threads(t_simulation *sim, t_thread_data *tdata)
{
	int	i;

	i = 0;
	sim->start_time = ft_get_time_ms();
	while (i < sim->config.number_of_coders)
	{
		tdata[i].coder = &sim->coders[i];
		tdata[i].simulation = sim;
		if (pthread_create(&sim->coders[i].thread, NULL, ft_coder_routine,
				&tdata[i]) != 0)
		{
			ft_stop_simulation(sim);
			return (0);
		}
		sim->created_coders++;
		i++;
	}
	if (pthread_create(&sim->monitor_thread, NULL, ft_monitor, sim) != 0)
	{
		ft_stop_simulation(sim);
		return (0);
	}
	sim->monitor_created = 1;
	return (1);
}

int	main(int argc, char **argv)
{
	t_config		config;
	t_simulation	sim;
	t_thread_data	*tdata;
	int				status;
	int				join_status;

	if (!ft_parse(argc, argv, &config))
		return (1);
	if (!ft_setup_simulation(&sim, config))
	{
		ft_cleanup(&sim);
		return (1);
	}
	tdata = malloc(sizeof(t_thread_data) * config.number_of_coders);
	if (!tdata)
	{
		ft_cleanup(&sim);
		return (1);
	}
	ft_create_thread_utils(&status, &join_status, &sim, tdata);
	return (0);
}
