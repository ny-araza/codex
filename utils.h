/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:43:56 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/03 08:14:26 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

int			ft_isdigit(int c);
void		*ft_allocate(size_t count, unsigned long size);
void		*ft_free_all_thread(pthread_t *thread, int size);
void		*ft_free_all_mutex(t_coder *coder, int size);
void		*ft_free_all_dongle(t_coder *coder, int size);
long long	ft_get_time_ms();

#endif