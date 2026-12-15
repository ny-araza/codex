/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:01:19 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/15 13:43:37 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	ft_stock_config(long value, int index, t_config *config)
{
	if (index == 1 && value >= 0 && value <= 2147483647)
		config->number_of_coders = (int)value;
	else if (index == 2 && value >= 0)
		config->time_to_burnout = value;
	else if (index == 3 && value >= 0)
		config->time_to_compile = value;
	else if (index == 4 && value >= 0)
		config->time_to_debug = value;
	else if (index == 5 && value >= 0)
		config->time_to_refactor = value;
	else if (index == 6 && value > 0 && value <= 2147483647)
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
	else if (str[0] == 'f' && str[1] == 'i' && str[2] == 'f'
		&& str[3] == 'o' && str[4] == '\0')
		config->scheduler = -1;
	else
		return (0);
	return (1);
}

static int	ft_print_parse_error(char *message, int index)
{
	if (index != 0)
		printf("%s %d\n", message, index);
	else
		printf("%s\n", message);
	return (printf("Argument must be: ./codexion number_of_coders\
        time_to_burnout time_to_compile time_to_debug time_to_refactor\
        number_of_compiles_required dongle_cooldown scheduler"));
}

int	ft_parse(int argc, char **argv, t_config *config)
{
	long	value;
	int		i;

	i = 1;
	value = 0;
	if (!config || argc != 9)
		return (ft_print_parse_error(
				"Error: invalid number of arguments", 0), 0);
	while (i <= 7)
	{
		value = ft_atoi(argv[i]);
		if (value == -1)
			return (ft_print_parse_error("Error: invalid argument", i), 0);
		if (!ft_stock_config(value, i, config))
			return (ft_print_parse_error("Error: invalid argument", i), 0);
		i++;
	}
	if (!ft_parse_scheduler(argv[8], config))
		return (ft_print_parse_error(
				"Error: scheduler must be fifo or edf", 0), 0);
	return (1);
}
