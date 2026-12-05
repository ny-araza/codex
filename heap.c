#include "heap.h"
#include <stdlib.h>

int ft_heap_init(t_heap *heap, int capacity) {
  heap->coder = malloc(sizeof(t_coder) * capacity);
  if (!heap->coder)
    return (0);
  heap->capacity = capacity;
  heap->size = 0;
  return (1);
};

void ft_swap(t_coder *coder_a, t_coder *coder_b) {
  t_coder temp;
  temp = *coder_b;
  *coder_b = *coder_a;
  *coder_a = temp;
}

void ft_heapify_up(t_heap *heap, int index) {
  int parent;

  while (index > 0) {
    parent = (index - 1) / 2;
    if (heap->coder[parent].timestamp <= heap->coder[index].timestamp)
      break;
    ft_swap(&heap->coder[parent], &heap->coder[index]);
    index = parent;
  }
}

void ft_heapify_down(t_heap *heap, int index) {
  int left;
  int right;
  int smallest;

  while (1) {
    left = 2 * index + 1;
    right = 2 * index + 2;
    smallest = index;

    if (left < heap->size &&
        heap->coder[left].timestamp < heap->coder[smallest].timestamp)
      smallest = left;
    if (right < heap->size &&
        heap->coder[right].timestamp < heap->coder[smallest].timestamp)
      smallest = right;
    if (smallest == index)
      break;
    ft_swap(&heap->coder[index], &heap->coder[smallest]);
    index = smallest;
  }
}

void ft_heap_push(t_heap *heap, t_coder coder) {
  int i;

  i = heap->size;
  heap->coder[i] = coder;
  heap->size++;
  ft_heapify_up(heap, i);
}

t_coder ft_get_priority(t_heap *heap) {
  t_coder coder;
  coder = heap->coder[0];
  return (coder);
}

void ft_heap_pop(t_heap *heap) {
  if (heap->size == 0)
    return;
  heap->coder[0] = heap->coder[heap->size - 1];
  heap->size--;
  if (heap->size > 0)
    ft_heapify_down(heap, 0);
}
