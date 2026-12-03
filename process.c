/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 09:58:43 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/03 13:13:58 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "parse.h"
#include <stdlib.h>
#include "utils.h"
#include <unistd.h>
#include "heap.h"

void	ft_do_turn(t_coder *coder)
{
	printf("compilig %d\n", coder->id);
	// printf("compiling time %d\n", coder->config->time_to_compile);
	usleep(coder->config->time_to_compile);
}

void	*get_dongle(void	*args)
{
	t_heap	heap;
	int		i;

	i = 0;
	heap = *(t_heap*)args;
	while (i < heap.size)
	{
		printf("coder %d = %lld\n", i, heap.coder[i].timestamp);
		i++;
	}
	
	return (NULL);
}

void	*ft_process(t_config *config)
{
	pthread_t	*thread;
	t_heap		heap;
	t_coder		coder;
	int			i;

	thread = ft_allocate(sizeof(*thread), config->nbr_of_coder);
	
	i = 0;

	if (ft_heap_init(&heap, config->nbr_of_coder) == 0)
		return (NULL);
	if (!thread)
		return (NULL);
	while (i < config->nbr_of_coder)
	{
		coder.config = config;
		coder.id = i;
		coder.start = ft_get_time_ms();
		coder.timestamp = ft_get_time_ms();
		ft_heap_push(&heap, coder);
		pthread_create(&thread[i], NULL, get_dongle, &heap);
		i++;
	}

	ft_free_all_thread(thread, config->nbr_of_coder);

	free(thread);
	free(heap.coder);
	return (NULL);
}
