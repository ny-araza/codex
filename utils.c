/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:45:24 by ny-araza          #+#    #+#             */
/*   Updated: 2026/11/30 20:02:23 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include<stdlib.h>
#include<stdio.h>
#include <pthread.h>

int	ft_isdigit(unsigned int c)
{
	if (c >= 48 && c < 58)
		return (1);
	return (-1);
}

void	*ft_allocate(void *tab, unsigned long size)
{
	tab = malloc(sizeof(typeof(tab)) * size);
	if (!tab)
	{
		printf("An error occured: malloc returned NULL");
		return (NULL);
	}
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
