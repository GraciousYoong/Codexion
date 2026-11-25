/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:30:01 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/25 12:30:01 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_all(t_data *data, int dongles_ok, int coders_ok)
{
	while (--dongles_ok >= 0)
	{
		pthread_mutex_destroy(&data->dongles[dongles_ok].dongle_lock);
		pthread_cond_destroy(&data->dongles[dongles_ok].dongle_cond);
		free(data->dongles[dongles_ok].waiting_list.array);
	}
	while (--coders_ok >= 0)
		pthread_mutex_destroy(&data->coders[coders_ok].coder_lock);
	free(data->dongles);
	free(data->coders);
}

void	clean(t_data *data)
{
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->simulation_lock);
	pthread_mutex_destroy(&data->seq_lock);
	destroy_all(data, data->number_of_coders, data->number_of_coders);
}
