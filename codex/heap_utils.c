/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:14:09 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/15 13:43:19 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_has_higher_priority(t_heap *heap, t_coder *a, t_coder *b)
{
	if (heap->scheduler == 1 && a->deadline != b->deadline)
		return (a->deadline < b ->deadline);
	if (heap->scheduler == 0 && a->request_time != b->request_time)
		return (a->request_time < b->request_time);
	if (heap->scheduler == -1 && a->request_time != b->request_time)
		return (a->request_time > b->request_time);
	return (a->id < b->id);
}

void	ft_heapify_down(t_heap *heap, int i)
{
	int		left;
	int		right;
	int		best;
	t_coder	*temp;

	while (1)
	{
		left = i * 2 + 1;
		right = i * 2 + 2;
		best = i;
		if (left < heap->size
			&& ft_has_higher_priority(heap, heap->coders[left],
				heap->coders[best]))
			best = left;
		if (right < heap->size
			&& ft_has_higher_priority(heap, heap->coders[right],
				heap->coders[best]))
			best = right;
		if (best == i)
			break ;
		temp = heap->coders[i];
		heap->coders[i] = heap->coders[best];
		heap->coders[best] = temp;
		i = best;
	}
}

void	ft_heapify_up(t_heap *heap, int i)
{
	int		parent;
	t_coder	*temp;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!ft_has_higher_priority(heap, heap->coders[i],
				heap->coders[parent]))
			break ;
		temp = heap->coders[parent];
		heap->coders[parent] = heap->coders[i];
		heap->coders[i] = temp;
		i = parent;
	}
}

int	ft_heap_remove(t_heap *heap, t_coder *coder)
{
	int	i;

	i = 0;
	while (i < heap->size && heap->coders[i] != coder)
		i++;
	if (i == heap->size)
		return (0);
	heap->size--;
	if (i != heap->size)
	{
		heap->coders[i] = heap->coders[heap->size];
		ft_heapify_up(heap, i);
		ft_heapify_down(heap, i);
	}
	return (1);
}
