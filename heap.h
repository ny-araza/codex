/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 08:23:54 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/03 13:14:20 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

typedef struct s_heap
{
	t_coder		*coder;
	int			capacity;
	int			size;
}	t_heap;

int		ft_heap_init(t_heap *heap, int capacity);
void	ft_heap_push(t_heap *heap, t_coder coder);
