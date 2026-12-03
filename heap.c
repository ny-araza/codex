#include "heap.h"
#include <stdlib.h>

int	ft_heap_init(t_heap *heap, int capacity)
{
	heap->coder = malloc(sizeof(t_coder) * capacity);
	if (!heap->coder)
		return (0);
	heap->capacity = capacity;
	heap->size = 0;
	return (1);
};

void	ft_swap(t_coder *coder_a, t_coder *coder_b)
{
	t_coder	temp;
	temp = *coder_a;
	*coder_b = *coder_a;
	*coder_a = temp;
}

void	ft_heapify_up(t_heap *heap, int index)
{
	int	parent;

	while (index > 0)
	{
		parent = (index - 1)/2;
		if (heap->coder[parent].timestamp <= heap->coder[index].timestamp)
			break;
		ft_swap(&heap->coder[parent], &heap->coder[index]);
		index = parent;
	}
}

void	ft_heap_push(t_heap *heap, t_coder coder)
{
	int	i;

	i = heap->size;
	heap->coder[i] = coder;
	heap->size++;
	ft_heapify_up(heap, i);
}

t_coder	ft_get_priority(t_heap *heap)
{
	t_coder	coder;
	coder = heap->coder[0];
	return (coder);
}

void	ft_heap_pop(t_heap *heap)
{
	
}