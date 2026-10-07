/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 17:09:17 by gyoong            #+#    #+#             */
/*   Updated: 2026/10/07 19:05:32 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int ac, char **av)
{
	t_data	data;
	
	if (ac != 9)
		error_exit(ERR_USAGE, NULL);
	else
	{
		parse_input(&data, av);
		data_init(&data);
		simulation_start(&data);
		clean(&data);
	}
}