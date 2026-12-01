/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 09:07:17 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/01 07:02:18 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H
# include <pthread.h>

typedef struct s_config
{
	int		nbr_of_coder;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}	t_config;

typedef	struct s_coder
{
	int			id;
	int			is_compiling;
	int			is_debugging;
	int			is_refactoring;
	int			*have_dongle;
	t_config	*config;

}	t_coder;

typedef struct s_dongle
{
	int				id;
	t_coder			*coder;
	pthread_mutex_t	mutex;
} t_dongle;

int	ft_parse(int argc, char **argv, t_config *config);

#endif