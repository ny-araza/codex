/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:45:24 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/03 08:13:02 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include<stdlib.h>
#include<stdio.h>
#include<pthread.h>
#include "parse.h"
#include <sys/time.h>

int	ft_isdigit(unsigned int c)
{
	if (c >= 48 && c < 58)
		return (1);
	return (-1);
}

void	*ft_allocate(size_t count, unsigned long size)
{
	void	*tab;
	tab = malloc(count * size);
	if (!tab)
		return (NULL);
	return (tab);
}

void	*ft_free_all_thread(pthread_t *thread, int size)
{
	int	j;

	j = 0;
	while (j < size)
	{
		pthread_join(thread[j], NULL);
		j++;
	}
	return (NULL);

}

void	*ft_free_all_mutex(t_coder *coder, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		pthread_mutex_destroy(&coder[i].dongle->mutex);
		free(coder[i].dongle);
		i++;
	}
	return (NULL);
}

long long	ft_get_time_ms()
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)(tv.tv_sec * 1000) + (long long)(tv.tv_usec / 1000));
}
