/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:44:23 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/25 12:44:23 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

//draft
void	start_simulation(t_data *data)
{
	int	i;

	data->start_time = get_time_ms();
	i = -1;
	while (++i < data->number_of_coders)
		data->coders[i].last_compile = data->start_time;
}
