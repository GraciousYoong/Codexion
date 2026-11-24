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
Proper usage: ./codexion <no_of_coders>
<time_to_burnout> <time_to_compile> <time_to_debug>
<time_to_refactor> <no_of_compiles_required> <dongle_cooldown> <scheduler>
*/

static bool	is_space(const char c)
{
	return (c == 32 || (c >= 9 && c <= 12));
}

static long	ft_atol(const char *arg)
{
	const char	*str;
	long		num;

	num = 0;
	str = arg;
	while (is_space(*str))
		str++;
	if (*str == '+')
		str++;
	if (*str < '0' || *str > '9')
		error_exit(ERR_INVALID_NUMBER, arg);
	while (*str >= '0' && *str <= '9')
	{
		num = num * 10 + (*str - '0');
		if (num > INT_MAX)
			error_exit(ERR_INT_OVERFLOW, arg);
		str++;
	}
	while (is_space(*str))
		str++;
	if (*str != '\0')
		error_exit(ERR_INVALID_NUMBER, arg);
	return (num);
}

void	parse_input(t_data *data, char **av)
{
	data->number_of_coders = ft_atol(av[1]);
	data->time_to_burnout = ft_atol(av[2]);
	data->time_to_compile = ft_atol(av[3]);
	data->time_to_debug = ft_atol(av[4]);
	data->time_to_refactor = ft_atol(av[5]);
	data->number_of_compiles_required = ft_atol(av[6]);
	data->dongle_cooldown = ft_atol(av[7]);
	if (data->number_of_coders < 1)
		error_exit(ERR_CODER_NUM, av[1]);
	if (strcmp(av[8], "fifo") == 0)
		data->scheduler = FIFO;
	else if (strcmp(av[8], "edf") == 0)
		data->scheduler = EDF;
	else
		error_exit(ERR_INVALID_SCHEDULER, av[8]);
}
