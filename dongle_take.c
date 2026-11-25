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

static bool	can_take(t_dongle *dongle, t_coder *coder)
{

}

static void	prepare_request(t_coder *coder)
{

}

static bool	take_dongle(t_coder *coder, t_dongle *dongle)
{
	struct timespec	ts;

	pthread_mutex_lock(&dongle->dongle_lock);
}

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