/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 11:00:43 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/25 11:00:43 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	print_status(t_coder *coder, const char *msg)
{
	t_ms	timestamp;
	t_data	*data;

	data = coder->data;
	pthread_mutex_lock(&data->print_lock);
	if (!is_stopped(data))
	{
		timestamp = get_time_ms() - data->start_time;
		printf("%ld %d %s\n", timestamp, coder->coder_id, msg);
	}
	pthread_mutex_unlock(&data->print_lock);
}

void	print_burnout(t_coder *coder)
{
	t_data	*data;
	t_ms	timestamp;

	data = coder->data;
	pthread_mutex_lock(&data->print_lock);
	stop_simulation(data);
	timestamp = get_time_ms() - data->start_time;
	printf("%ld %d burned out\n", timestamp, coder->coder_id);
	pthread_mutex_unlock(&data->print_lock);
}
