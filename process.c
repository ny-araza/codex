/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 09:58:43 by ny-araza          #+#    #+#             */
/*   Updated: 2026/11/30 20:04:11 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "parse.h"
#include <pthread.h>
#include <stdlib.h>
#include "utils.h"

void	*hello(void	*args)
{
	int	value;

	value = *(int*)args;
	printf("thread %d\n", value);
	return (NULL);
}


void	*ft_process(t_config *config)
{
	pthread_t	*thread;
	int			i;
	int			*index;
	int			j;

	j = 0;
	thread = ft_allocate(&thread, config->nbr_of_coder);
	index = ft_allocate(&index, config->nbr_of_coder);
	i = 0;
	if (!thread)
		return (NULL);
	if (!index)
		return (NULL);
	while (i < config->nbr_of_coder)
	{
		index[i] = i + 1;
		pthread_create(&thread[i], NULL, hello, &index[i]);
		i++;
	}

	ft_free_all_thread(thread, config->nbr_of_coder);
	free(index);
	free(thread);
	return (NULL);
}
