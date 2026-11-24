/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 19:19:21 by gyoong            #+#    #+#             */
/*   Updated: 2026/10/07 19:34:43 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_error	init_global_mutex(t_data *data)
{
	data->end_simulation = false;
	data->next_seq = 1;
	if (pthread_mutex_init(&data->print_lock, NULL) != 0)
		return (ERR_MUTEX);
	if (pthread_mutex_init(&data->simulation_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&data->print_lock);
		return (ERR_MUTEX);
	}
	if (pthread_mutex_init(&data->seq_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&data->print_lock);
		pthread_mutex_destroy(&data->simulation_lock);
		return (ERR_MUTEX);
	}
	return (ERR_NONE);
}

static t_error	init_dongle(t_dongle *dongle, int id)
{
	memset(dongle, 0, sizeof(t_dongle));
	dongle->dongle_id = id;
	dongle->waiting_list.capacity = 2;
	dongle->waiting_list.array = malloc(sizeof(t_coder *) * 2);
	if (!dongle->waiting_list.array)
		return (ERR_MALLOC);
	if (pthread_mutex_init(&dongle->dongle_lock, NULL) != 0)
	{
		free(dongle->waiting_list.array);
		return (ERR_MUTEX);
	}
	if (pthread_cond_init(&dongle->dongle_cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->dongle_lock);
		free(dongle->waiting_list.array);
		return (ERR_COND);
	}
	return (ERR_NONE);
}

static t_error	init_coder(t_data *data, int i)
{
	t_coder	*coder;

	coder = &data->coders[i];
	memset(coder, 0, sizeof(t_coder));
	coder->coder_id = i + 1;
	coder->data = data;
	coder->left_dongle = &data->dongles[i];
	coder->right_dongle = &data->dongles[(i + 1) % data->number_of_coders];
	if (pthread_mutex_init(&coder->coder_lock, NULL) != 0)
		return (ERR_MUTEX);
	return (ERR_NONE);
}

static void	init_fail(t_data *data, int dongles_ok, int coders_ok, t_error err)
{
	while (--dongles_ok >= 0)
	{
		pthread_cond_destroy(&data->dongles[dongles_ok].dongle_cond);
		pthread_mutex_destroy(&data->dongles[dongles_ok].dongle_lock);
		free(data->dongles[dongles_ok].waiting_list.array);
	}
	while (--coders_ok >= 0)
		pthread_mutex_destroy(&data->coders[coders_ok].coder_lock);
	free(data->dongles);
	free(data->coders);
	error_exit(err, NULL);
}

void	data_init(t_data *data)
{
	int		i;
	t_error	err;

	data->coders = malloc(sizeof(t_coder) * data->number_of_coders);
	data->dongles = malloc(sizeof(t_dongle) * data->number_of_coders);
	if (!data->coders || !data->dongles)
		init_fail(data, 0, 0, ERR_MALLOC);
	i = -1;
	while (++i < data->number_of_coders)
	{
		err = init_dongle(&data->dongles[i], i + 1);
		if (err != ERR_NONE)
			init_fail(data, i, 0, err);
	}
	i = -1;
	while (++i < data->number_of_coders)
	{
		err = init_coder(data, i);
		if (err != ERR_NONE)
			init_fail(data, data->number_of_coders, i, err);
	}
	err = init_global_mutex(data);
	if (err != ERR_NONE)
		init_fail(data, data->number_of_coders, data->number_of_coders, err);
}
