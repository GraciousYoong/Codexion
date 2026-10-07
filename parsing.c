/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 17:09:26 by gyoong            #+#    #+#             */
/*   Updated: 2026/10/07 19:44:15 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Proper usage: ./codexion <no_of_coders> \
<time_to_burnout> <time_to_compile> <time_to_refactor> \
<time_to_debug> <no_of_compiles_required> <dongle_cooldown> <scheduler>
*/

static long	ft_atol(const char *str)
{
	long	num;
	
	num  = 0;
	str = valid_input(str);
}

void	parse_input(t_data *data, char **av)
{
	data->number_of_coders = ft_atol(av[1]);
	data->time_to_burnout = ft_atol(av[2]);
	data->time_to_compile = ft_atol(av[3]);
	data->time_to_refactor = ft_atol(av[4]);
	data->time_to_debug = ft_atol(av[5]);
	data->number_of_compiles_required = ft_atol(av[6]);
	data->dongle_cooldown = ft_atol(av[7]);
	if (av[8] == "fifo" || av[8] == "edf")
		data->scheduler = av[8];
	else
		error_exit(ERR_INVALID_SCHEDULER, av[7]);
}
