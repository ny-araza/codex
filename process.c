/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 09:58:43 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/02 06:39:17 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "parse.h"
#include <stdlib.h>
#include "utils.h"
#include <unistd.h>

void	ft_do_turn(t_coder *coder)
{
	printf("compilig %d", coder->id);
	usleep(coder->config->time_to_compile);
}

void	*get_dongle(void	*args)
{
	t_coder	*coder;

	coder = (t_coder*)args;
	pthread_mutex_lock(&coder->dongle->mutex);
	printf("coder %d taken dongle %d\n", coder->id, coder->dongle->id);
	pthread_mutex_unlock(&coder->dongle->mutex);
	return (NULL);
}

void	*ft_process(t_config *config)
{
	pthread_t	*thread;
	t_coder		*coder;
	int			i;
	
	thread = ft_allocate(sizeof(*thread), config->nbr_of_coder);
	coder = ft_allocate(sizeof(t_coder), config->nbr_of_coder);

	i = 0;
	if (!thread)
		return (NULL);
	if (!coder)
		return (NULL);
	while (i < config->nbr_of_coder)
	{
		coder[i].id = i;
		coder[i].dongle = ft_allocate(sizeof(t_dongle), 1);
		if (!coder[i].dongle)
			return (NULL);
		coder[i].dongle->id = i;
		pthread_mutex_init(&coder[i].dongle->mutex, NULL);
		pthread_create(&thread[i], NULL, get_dongle, &coder[i]);
		i++;
	}

	ft_free_all_thread(thread, config->nbr_of_coder);
	
	free(thread);
	ft_free_all_mutex(coder, config->nbr_of_coder);
	free(coder);
	return (NULL);
}
