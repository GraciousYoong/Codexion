/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 17:17:58 by gyoong            #+#    #+#             */
/*   Updated: 2026/10/07 19:05:18 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	print_input_error(t_error error, const char *detail)
{
	if (error == ERR_USAGE)
		fprintf(stderr,
			"Error: Incorrect usage.\n"
			"Usage: ./codexion <no_of_coders> <time_to_burnout> "
			"<time_to_compile> <time_to_debug> <time_to_refactor> "
			"<no_of_compiles_required> <dongle_cooldown> <scheduler>\n");
	else if (error == ERR_INVALID_NUMBER)
		fprintf(stderr,
			"Error: \"%s\" is not a valid number.\n"
			"Expected: a positive integer.\n", detail);
	else if (error == ERR_INT_OVERFLOW)
		fprintf(stderr,
			"Error: \"%s\" is too large.\n"
			"Expected: a positive integer no greater than %d.\n",
			detail, INT_MAX);
	else if (error == ERR_CODER_NUM)
		fprintf(stderr,
			"Error: \"%s\" is not a valid number of coders.\n"
			"Expected: at least 1 coder.\n", detail);
	else if (error == ERR_INVALID_SCHEDULER)
		fprintf(stderr,
			"Error: \"%s\" is not a valid scheduler.\n"
			"Accepted values: \"fifo\" or \"edf\".\n", detail);
}

static void	print_system_error(t_error error)
{
	if (error == ERR_MALLOC)
		fprintf(stderr, "Error: Memory allocation failed.\n");
	else if (error == ERR_THREAD)
		fprintf(stderr, "Error: Failed to create a thread.\n");
	else if (error == ERR_MUTEX)
		fprintf(stderr, "Error: Failed to initialize a mutex.\n");
	else if (error == ERR_COND)
		fprintf(stderr,
			"Error: Failed to initialize a condition variable.\n");
}

void	error_exit(t_error error, const char *detail)
{
	print_input_error(error, detail);
	print_system_error(error);
	exit(EXIT_FAILURE);
}
