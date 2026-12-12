/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:26:35 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/08 13:37:57 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <stdio.h>

int	ft_create_thread_utils(
	int *status, int *join_status, t_simulation *sim, t_thread_data *tdata)
{
	*status = ft_start_threads(sim, tdata);
	if (!status)
		ft_stop_simulation(sim);
	*join_status = ft_join_threads(sim);
	free(tdata);
	ft_cleanup(sim);
	if (!*status || *join_status != 0)
	{
		if (*join_status != 0)
			fprintf(stderr, "Error: pthread_join failed\n");
		return (1);
	}
	return (0);
}
