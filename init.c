/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:04:59 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 11:24:29 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	sim->coders = malloc(sizeof(t_coder) * sim->config.number_of_coders);
	if (!sim->coders)
		return (0);
	while (i < sim->config.number_of_coders)
	{
		sim->coders[i].last_compile_start = 0;
		sim->coders[i].id = i + 1;
		sim->coders[i].compile_count = 0;
		sim->coders[i].is_compiling = 0;
		sim->coders[i].is_burned_out = 0;
		sim->coders[i].request_time = 0;
		sim->coders[i].left_dongle = NULL;
		sim->coders[i].right_dongle = NULL;
		i++;
	}
	return (i);
}

int	ft_init_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	sim->dongles = malloc(sizeof(t_dongle) * sim->config.number_of_coders);
	if (!sim->dongles)
		return (0);
	while (i < sim->config.number_of_coders)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].available = 1;
		sim->dongles[i].available_at = 0;
		i++;
	}
	return (i);
}

void	ft_link_dongles(t_simulation *sim)
{
	int	i;
	int	count;

	i = 0;
	count = sim->config.number_of_coders;
	while (i < count)
	{
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % count];
		i++;
	}
}

int	ft_init_sync_all(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->print_mutex, NULL) != 0)
	{
		pthread_cond_destroy(&sim->state_cond);
		pthread_mutex_destroy(&sim->state_mutex);
		pthread_cond_destroy(&sim->resource_cond);
		pthread_mutex_destroy(&sim->resource_mutex);
		return (0);
	}
	return (1);
}

int	ft_init_sync(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->resource_mutex, NULL) != 0)
		return (0);
	if (pthread_cond_init(&sim->resource_cond, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->resource_mutex);
		return (0);
	}
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
	{
		pthread_cond_destroy(&sim->resource_cond);
		pthread_mutex_destroy(&sim->resource_mutex);
		return (0);
	}
	if (pthread_cond_init(&sim->state_cond, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->state_mutex);
		pthread_cond_destroy(&sim->resource_cond);
		pthread_mutex_destroy(&sim->resource_mutex);
		return (0);
	}
	if (ft_init_sync_all(sim) == 0)
		return (0);
	return (1);
}
