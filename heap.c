/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:08:57 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 08:42:42 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>

int	ft_heap_init(t_heap *heap, int capacity, int scheduler)
{
	if (!heap || capacity <= 0)
		return (0);
	heap->coders = malloc(sizeof(t_coder *) * capacity);
	if (!heap->coders)
		return (0);
	heap->size = 0;
	heap->capacity = capacity;
	heap->scheduler = scheduler;
	return (1);
}

int	ft_heap_push(t_heap *heap, t_coder *coder)
{
	int	i;

	if (!heap || !coder || heap->size >= heap->capacity)
		return (0);
	i = heap->size;
	heap->coders[i] = coder;
	heap->size++;
	ft_heapify_up(heap, i);
	return (1);
}

t_coder	*ft_heap_peek(t_heap *heap)
{
	if (!heap || heap->size == 0)
		return (NULL);
	return (heap->coders[0]);
}

t_coder	*ft_heap_pop(t_heap *heap)
{
	t_coder	*top;

	if (!heap || heap->size == 0)
		return (NULL);
	top = heap->coders[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->coders[0] = heap->coders[heap->size];
		ft_heapify_down(heap, 0);
	}
	return (top);
}

void	ft_heap_destroy(t_heap *heap)
{
	if (!heap)
		return ;
	free(heap->coders);
	heap->coders = NULL;
	heap->size = 0;
	heap->capacity = 0;
}
