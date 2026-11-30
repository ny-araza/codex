/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 09:58:45 by ny-araza          #+#    #+#             */
/*   Updated: 2026/11/30 19:24:14 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PROCESS_H
# define PROCESS_H
# include <pthread.h>

void	*ft_process(t_config *s_config);

typedef	struct s_list_coder
{
	int			is_compiling;
	int			is_debuging;
	int			is_refactoring;
	int			*have_dongle;
	pthread_t	*thread;
	
}	t_list_coder;


#endif