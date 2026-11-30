/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_take.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 18:28:11 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/25 18:28:11 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Checks if this coder is allowed to take the dongle right now.
All three must be true:
  1. the coder is at the front of the dongle's waiting line (heap top)
  2. nobody is currently holding the dongle (!in_use)
  3. the cooldown has passed (now >= available_at)
Caller must hold the dongle's dongle_lock.
*/
static bool	can_take(t_dongle *dongle, t_coder *coder)
{
	return (dongle->waiting_list.size > 0
		&& dongle->waiting_list.list.array[0] == coder
		&& !dongle->in_use
		&& get_time_ms() >= dongle->available_at);
}

/*
Gives the coder its "ticket" before it queues for any dongle.
- request_seq: next number from the shared counter (under seq_lock),
  used for FIFO order and as the EDF tie-breaker.
- burnout_deadline: last_compile + time_to_burnout, used for EDF.
Set once per compile attempt, so the coder has the same ticket in
both dongles' lines and its place in the heap never shifts.
*/
static void	prepare_request(t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	pthread_mutex_lock(&data->seq_lock);
	coder->request_seq = data->next_seq;
	data->next_seq++;
	pthread_mutex_unlock(&data->seq_lock);
	coder->burnoutt_deadline = coder->last_compile + data->time_to_burnout;
}

/*
Waits for and takes ONE dongle.
- Locks the dongle, joins its waiting line (heap_push).
- Loops until can_take() is true:
  - if the simulation stopped: unlock and return false.
  - if I'm first and it's free but cooling down: timedwait until
    available_at (nobody signals when a cooldown ends).
  - otherwise: wait until a release broadcasts.
  pthread_cond_wait releases the lock while sleeping and re-locks it
  on waking, so other coders can use the dongle meanwhile.
- Then leaves the line (heap_pop), marks the dongle in_use, unlocks.
Returns true if the dongle was taken.
*/
static bool	take_dongle(t_coder *coder, t_dongle *dongle)
{
	struct timespec	ts;

	pthread_mutex_lock(&dongle->dongle_lock);
	heap_push(&dongle->waiting_list, coder);
	while (!can_take(dongle, coder))
	{
		if (is_stopped(coder->data))
		{
			pthread_mutex_unlock(&dongle->dongle_lock);
			return (false);
		}
		if (dongle->waiting_list.array[0] && !dongle->in_use)
		{
			ms_to_timespec(dongle->available_at, &ts);
			pthread_cond_timedwait(&dongle->dongle_cond,
				&dongle->dongle_lock, &ts);
		}
		else
			pthread_cond_timedwait(&dongle->dongle_cond, &dongle->dongle_lock);
	}
	heap_pop(&dongle->waiting_list);
	dongle->in_use = true;
	pthread_mutex_unlock(&dongle->dongle_lock);
	return (true);
}

/*
Takes both dongles a coder needs to compile.
- Deadlock prevention: always take the dongle with the smaller id
  first. This breaks the circular wait (Coffman condition), because
  the last coder reaches for dongle 1 before dongle N.
- Gets the ticket once (prepare_request), then takes each dongle and
  logs "has taken a dongle" after each (after unlocking it).
- 1 coder: left == right, so after the only dongle it waits until
  the monitor stops the simulation (burnout), then returns false.
Returns true when both are held, false if the simulation stopped.
*/
bool	take_both_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left_dongle;
	second = coder->right_dongle;
	if (first->dongle_id > second->dongle_id)
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	prepare_request(coder);
	if (!take_dongle(coder, first))
		return (false);
	print_status(coder, "has taken a dongle");
	if (first == second)
	{
		while (!is_stopped(coder->data))
			usleep(500);
		return (false);
	}
	if (!take_dongle(coder, second))
		return (false);
	print_status(coder, "has taken a dongle");
	return (true);
}
