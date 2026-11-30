/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:39:41 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/30 13:39:41 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Checks if one coder has burned out.
- Reads last_compile under coder_lock (the coder writes it at the
  same time, so both sides must lock).
- If more than time_to_burnout ms have passed since the start of the
  coder's last compile, calls print_burnout, which prints the line
  AND sets the stop flag in one locked step, so nothing prints after.
Returns true if this coder burned out.
*/
static bool	check_burnout(t_coder *coder)
{
	t_ms	last;

	pthread_mutex_lock(&coder->coder_lock);
	last = coder->last_compile;
	pthread_mutex_unlock(&coder->coder_lock);
	if (get_time_ms() - last >= coder->data->time_to_burnout)
	{
		print_burnout(coder);
		return (true);
	}
	else
		return (false);
}

/*
Checks if every coder has compiled at least
number_of_compiles_required times.
- Reads each compile_count under its coder_lock.
- Returns false as soon as one coder is below the target.
*/
static bool	all_compiled(t_data *data)
{
	int		i;
	long	count;

	i = -1;
	while (++i < data->number_of_coders)
	{
		pthread_mutex_lock(data->coders[i]->coder_lock);
		count = data->coders[i]->compile_count;
		pthread_mutex_unlock(data->coders[i]->coder_lock);
		if (count < data->number_of_compiles_required)
			return (false);
	}
	return (true);
}

/*
Wakes every coder that may be asleep waiting for a dongle.
- For each dongle: lock, broadcast its cond, unlock.
- Broadcasting while holding the lock prevents a lost wake-up: a
  coder can't slip between its is_stopped check and its cond wait.
Called once the simulation stops, so waiting coders see the stop
flag and exit instead of sleeping forever.
*/
void	wake_all_coders(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->number_of_coders)
	{
		pthreead_mutex_lock(&data->dongles[i].dongle_lock);
		pthread_cond_broadcast(&data->dongles[i].dongle_cond);
		pthreead_mutex_unlock(&data->dongles[i].dongle_lock);
	}
}

/*
The monitor thread (passed to pthread_create).
- About every 1 ms, until the simulation stops:
  - checks each coder for burnout (stops at the first one found),
  - if nobody burned out and everyone reached the compile target,
    stops the simulation.
  Checking every 1 ms keeps the burnout log well within the 10 ms
  the subject requires.
- After the loop, wakes all coders so their threads can finish.
Returns NULL (pthread_create requires a void * return).
*/
void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (!is_stopped(data))
	{
		i = -1;
		while (++i < data->number_of_coders)
		{
			if (check_burnout(&data->coders[i]))
				break ;
		}
		if (!is_stopped(data) && all_compiled(data))
			stop_simulation(data);
		usleep(1000);
	}
	wake_all_coders(data);
	return (NULL);
}
