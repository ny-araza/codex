/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 09:07:17 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/03 09:45:21 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H
# include <pthread.h>
# include <sys/time.h>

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

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
} t_dongle;

typedef	struct s_coder
{
	int			id;
	int			is_compiling;
	int			is_debugging;
	int			is_refactoring;
	long long	start;
	long long	timestamp;
	t_config	*config;
	t_dongle	*dongle;

}	t_coder;

int	ft_parse(int argc, char **argv, t_config *config);

#endif