/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 08:23:54 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/03 14:55:23 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include <pthread.h>

typedef struct s_heap
{
	t_coder			*coder;
	int				capacity;
	int				size;
	pthread_mutex_t	mutex;
}	t_heap;

int		ft_heap_init(t_heap *heap, int capacity);
void	ft_heap_push(t_heap *heap, t_coder coder);
t_coder	ft_get_priority(t_heap *heap);