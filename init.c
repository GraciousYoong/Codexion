/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 19:19:21 by gyoong            #+#    #+#             */
/*   Updated: 2026/10/07 19:21:10 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_data	*data_init(char **av)
{
	data->number_of_coders = ft_atol(av[1]);
	data->time_to_burnout = ft_atol(av[2]);
	data->time_to_compile = ft_atol(av[3]);
	data->time_to_refactor = ft_atol(av[4]);
	data->time_to_debug = ft_atol(av[5]);
	data->number_of_compiles_required = ft_atol(av[6]);
	data->dongle_cooldown = ft_atol(av[7]);
	if (av[8] == "FIFO" || av[8] == "EDF")
		data->scheduler = av[8];
	else
		error_exit(ERR_INVALID_SCHEDULER, av[7]);
}