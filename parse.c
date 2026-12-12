/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:01:19 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/12 10:31:10 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include <limits.h>
#include <stdio.h>

// static int	ft_check_number(char *str)
// {
// 	int	i;

// 	if (!str || !str[0])
// 		return (0);
// 	i = 0;
// 	while (str[i])
// 	{
// 		if (!ft_is_digit(str[i]))
// 			return (0);
// 		i++;
// 	}
// 	return (1);
// }

// static int	ft_atol_checked(char *str, long *result)
// {
// 	long	value;
// 	int		i;

// 	if (!ft_check_number(str))
// 		return (0);
// 	value = 0;
// 	i = 0;
// 	while (str[i])
// 	{
// 		if (value > (LONG_MAX - (str[i] - '0')) / 10)
// 			return (0);
// 		value = value * 10 + (str[i] - '0');
// 		i++;
// 	}
// 	*result = value;
// 	return (1);
// }

static int	ft_stock_config(long value, int index, t_config *config)
{
	if (index == 1 && value >= 0 && value <= 2147483647L)
		config->number_of_coders = (int)value;
	else if (index == 2 && value >= 0)
		config->time_to_burnout = value;
	else if (index == 3 && value >= 0)
		config->time_to_compile = value;
	else if (index == 4 && value >= 0)
		config->time_to_debug = value;
	else if (index == 5 && value >= 0)
		config->time_to_refactor = value;
	else if (index == 6 && value >= 0 && value <= 2147483647L)
		config->number_of_compiles_required = (int)value;
	else if (index == 7 && value >= 0)
		config->dongle_cooldown = value;
	else
		return (0);
	return (1);
}

static int	ft_parse_scheduler(char *str, t_config *config)
{
	if (str[0] == 'f' && str[1] == 'i' && str[2] == 'f'
		&& str[3] == 'o' && str[4] == '\0')
		config->scheduler = 0;
	else if (str[0] == 'e' && str[1] == 'd' && str[2] == 'f'
		&& str[3] == '\0')
		config->scheduler = 1;
	else
		return (0);
	return (1);
}

int	ft_parse(int argc, char **argv, t_config *config)
{
	long	value;
	int		i;

	i = 1;
	value = 0;
	if (!config || argc != 9)
		return (printf("Error: invalid number of arguments\n"), 0);
	while (i <= 7)
	{
		value = atoi(argv[i]);
		printf("value=%d\n", value >= 0);
		if (!ft_stock_config(value, i, config))
			return (printf("Error: invalid argument %d\n", i), 0);
		i++;
	}
	if (!ft_parse_scheduler(argv[8], config))
		return (printf("Error: scheduler must be fifo or edf\n"), 0);
	return (1);
}
