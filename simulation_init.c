/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation_init.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:48:25 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/30 15:48:25 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Cleans up when a pthread_create fails partway through.
- Stops the simulation and wakes any waiting coders.
- Joins the `created` coder threads that did start (waits for them
  to finish), so no thread is still running when memory is freed.
- Frees everything with clean(), then exits with ERR_THREAD.
*/
static void	thread_fail(t_data *data, int created)
{
	stop_simulation(data);
	wake_all_coders(data);
	while (--created >= 0)
	{
		pthread_join(data->coders[created].thread_id, NULL);
	}
	clean(data);
	error_exit(ERR_THREAD, NULL);
}

/*
Starts the simulation and waits for it to end.
- Sets start_time and every coder's last_compile to the same moment,
  so all burnout clocks start together (done before any thread runs,
  so no lock is needed).
- Creates one thread per coder (coder_routine), then the monitor
  thread (monitor_routine).
- Joins all coder threads, then the monitor: pthread_join waits for a
  thread to finish, so clean() in main never frees memory a thread
  is still using.
*/
void	start_simulation(t_data *data)
{
	int	i;

	data->start_time = get_time_ms();
	i = -1;
	while (++i < data->number_of_coders)
	{
		data->coders[i].last_compile = data->start_time;
	}
	i = -1;
	while (++i < data->number_of_coders)
	{
		if (pthread_create(&data->coders[i].thread_id, NULL,
				coder_routine, data->coders[i]) != 0)
			thread_fail(data, i);
	}
	if (pthread_create(&data->monitor, NULL,
			monitor_routine, data) != 0)
		thread_fail(data, data->number_of_coders);
	i = -1;
	while (++i < data->number_of_coders)
		pthread_join(data->coders[i].thread_id, NULL);
	pthread_join (data->monitor, NULL);
}
