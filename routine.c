/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:13:31 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/30 13:13:31 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Marks the start of a compile.
- Under coder_lock (the monitor reads these at the same time):
  - last_compile = now: resets the burnout clock. The spec measures
    burnout from the BEGINNING of the last compile.
  - compile_count++: counted at the start, so the monitor can stop
    the simulation as soon as everyone has begun their Nth compile.
The "is compiling" log is printed by coder_routine right after this.
*/
static void	start_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->coder_lock);
	coder->last_compile = get_time_ms();
	coder->compile_count++;
	pthread_mutex_unlock(&coder->coder_lock);
}

/*
The function each coder thread runs (passed to pthread_create).
- arg is the coder's address; cast it back to t_coder *.
- Loops until the simulation stops:
  take both dongles -> compile -> release -> debug -> refactor,
  logging each state change with print_status.
  - take_both_dongles returns false if the simulation stopped while
    waiting (or in the 1-coder case), so the coder leaves the loop.
  - Dongles are released right after compiling, so neighbours can
    use them while this coder debugs and refactors.
  - smart_sleep returns early on stop, so the coder exits quickly.
- Does NOT decide when to stop: that is the monitor's job.
Returns NULL (pthread_create requires a void * return).
*/
void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_data	*data;

	coder = (t_coder *)arg;
	data = coder->data;
	while (!is_stopped(data))
	{
		if (!take_both_dongles(coder))
			break ;
		start_compile(coder);
		print_status(coder, "is compiling");
		smart_sleep(data, data->time_to_compile);
		release_both_dongles(coder);
		print_status(coder, "is debugging");
		smart_sleep(data, data->time_to_debug);
		print_status(coder, "is refactoring");
		smart_sleep(data, data->time_to_refactor);
	}
	return (NULL);
}
