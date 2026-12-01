/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 09:58:43 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/01 07:22:37 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "parse.h"
#include <stdlib.h>
#include "utils.h"

void	*get_dongle(void	*args)
{
	t_dongle	*dongle;

	dongle = (t_dongle*)args;
	pthread_mutex_lock(&dongle->mutex);
	printf("dongle taken %d\n", dongle->id);
	pthread_mutex_unlock(&dongle->mutex);
	return (NULL);
}


void	*ft_process(t_config *config)
{
	pthread_t	*thread;
	t_dongle	*dongle;
	int			i;

	thread = ft_allocate(sizeof(*thread), config->nbr_of_coder);
	dongle = ft_allocate(sizeof(t_dongle), config->nbr_of_coder);
	i = 0;
	if (!thread)
		return (NULL);
	if (!dongle)
		return (NULL);
	while (i < config->nbr_of_coder)
	{
		dongle[i].id = i;
		pthread_mutex_init(&dongle[i].mutex, NULL);
		pthread_create(&thread[i], NULL, get_dongle, &dongle[i]);
		i++;
	}

	ft_free_all_thread(thread, config->nbr_of_coder);
	ft_free_all_mutex(*dongle, config->nbr_of_coder);

	free(thread);
	free(dongle);
	return (NULL);
}
