/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:05:22 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/24 18:05:22 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/* 
-Returns the current time in milliseconds.
-struct timeval declared in <sys/time.h>

struct timeval
{
	__time_t		tv_sec;		// Seconds.
	__suseconds_t	tv_usec;	// Microseconds.
};

*/
t_ms	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

/*
struct timespec             // used by pthread_cond_timedwait
{
	time_t	tv_sec;         // seconds
	long	tv_nsec;        // NANOseconds (0 to 999,999,999)
};
*/
void	ms_to_timespec(t_ms ms, struct timespec *ts)
{
	ts->tv_sec = ms / 1000;
	ts->tv_nsec = (ms % 1000) * 1000000;
}

/*Checks whether simulation ended.*/
bool	is_stopped(t_data *data)
{
	bool	stopped;

	pthread_mutex_lock(&data->simulation_lock);
	stopped = data->end_simulation;
	pthread_mutex_unlock(&data->simulation_lock);
	return (stopped);
}

/*Ends the simulation.*/
void	stop_simulation(t_data *data)
{
	pthread_mutex_lock(&data->simulation_lock);
	data->end_simulation = true;
	pthread_mutex_unlock(&data->simulation_lock);
}

/*
Sleeps for `duration` ms without oversleeping or ignoring a stop.
- Saves the finish time, then naps 0.5 ms at a time until the
  real clock reaches it, so small usleep delays don't add up.
- Checks the stop flag on every nap and returns early if the
  simulation has ended, so a coder never sleeps past a burnout.
- usleep syntax:
	#include <unistd.h>

	int	usleep(useconds_t usec); // usec / 1000 = ms
*/
void	smart_sleep(t_data *data, t_ms duration)
{
	t_ms	end;

	end = get_time_ms() + duration;
	while (get_time_ms() < end)
	{
		if (is_stopped(data))
			return ;
		usleep(500);
	}
}
