/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_release.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:31:49 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/30 12:31:49 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Puts ONE dongle back on the table.
- Marks it free (in_use = false).
- Starts its cooldown: available_at = now + dongle_cooldown.
- Broadcasts on its cond so the waiting neighbour wakes up and
  re-checks whether it can take it (or sets a timedwait for the
  cooldown).
All done under dongle_lock so no coder sees a half-updated dongle.
*/
static void	release_dongle(t_dongle *dongle, t_ms cooldown)
{
	pthread_mutex_lock(&dongle->dongle_lock);
	dongle->in_use = false;
	dongle->available_at = get_time_ms() + cooldown;
	pthread_cond_broadcast(&dongle->dongle_cond);
	pthread_mutex_unlock(&dongle->dongle_lock);
}

/*
Releases both of the coder's dongles after compiling.
- 1 coder: left == right, so the single dongle is released only once.
The order doesn't matter here: releasing never waits, so it can't
cause a deadlock.
*/
void	release_both_dongles(t_coder *coder)
{
	release_dongle(coder->left_dongle, coder->data->dongle_cooldown);
	if (coder->right_dongle != coder->left_dongle)
		release_dongle(coder->right_dongle, coder->data->dongle_cooldown);
}
