/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:43:56 by ny-araza          #+#    #+#             */
/*   Updated: 2026/11/30 20:03:21 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

int		ft_isdigit(int c);
void	*ft_allocate(void *tab, unsigned long size);
void	*ft_free_all_thread(pthread_t *thread, int size);

#endif