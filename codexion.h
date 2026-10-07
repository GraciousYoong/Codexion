/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 16:13:28 by gyoong            #+#    #+#             */
/*   Updated: 2026/10/07 17:13:21 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>

/*
Proper usage: ./codexion <no_of_coders> \
<time_to_burnout> <time_to_compile> <time_to_refactor> \
<no_of_compiles_required> <dongle_cooldown> <scheduler>

compile with -Wall -Wextra -Werror -pthread
*/

typedef pthread_mutex_t	t_mutex;
typedef long			t_ms;

typedef struct s_coder	t_coder;
typedef struct s_data	t_data;

typedef enum e_schedule
{
	FIFO = 1,
	EDF = 2
}	t_schedule;

typedef struct s_heap
{
	t_coder	**array;
	int		size;
	int		capacity;
}	t_heap;

typedef struct s_dongle
{
	t_mutex		dongle_lock;
	int			dongle_id;
	t_heap		waiting_list;
}	t_dongle;

typedef struct s_coder
{
	int			coder_id;
	long		compile_count;
	bool		compile_done;
	t_ms		last_compile;
	t_dongle	*left_dongle;
	t_dongle	*right_dongle;
	pthread_t	thread_id;
	t_ms		request_time; //FIFO
	t_ms		burnout_deadline; //EDF
	t_data		*data;
}	t_coder;

typedef struct s_data
{
	t_ms		number_of_coders;
	t_ms		time_to_burnout;
	t_ms		time_to_compile;
	t_ms		time_to_debug;
	t_ms		time_to_refactor;
	long		number_of_compiles_required;
	t_ms		dongle_cooldown;
	t_schedule	scheduler;
	t_ms		start_simulation;
	bool		end_simulation;
	t_coder		*coders; //array of coders
	t_dongle	*dongles; //array of dongles
	pthread_t	monitor;
}	t_data;

#endif
