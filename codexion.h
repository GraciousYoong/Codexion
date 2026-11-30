/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/07 16:13:28 by gyoong            #+#    #+#             */
/*   Updated: 2026/10/07 19:06:53 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <string.h>
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>

typedef pthread_mutex_t	t_mutex;
typedef pthread_cond_t	t_cond;
typedef long			t_ms;
typedef struct s_coder	t_coder;
typedef struct s_data	t_data;

typedef enum e_schedule
{
	FIFO = 1,
	EDF = 2
}	t_schedule;

typedef enum e_error
{
	ERR_NONE, // 0
	ERR_USAGE, // 1
	ERR_INVALID_NUMBER, // 2
	ERR_INT_OVERFLOW, // 3
	ERR_CODER_NUM, // 4
	ERR_INVALID_SCHEDULER, // 5
	ERR_MALLOC, // 6
	ERR_THREAD, // 7
	ERR_MUTEX, // 8
	ERR_COND, // 9
}	t_error;

typedef struct s_heap
{
	t_coder	**array;
	int		size;
	int		capacity;
}	t_heap;

typedef struct s_dongle
{
	t_mutex		dongle_lock;
	t_cond		dongle_cond; //a waiting coder sleeps on this
	int			dongle_id;
	bool		in_use;
	t_ms		available_at;
	t_heap		waiting_list;
}	t_dongle;

typedef struct s_coder
{
	int				coder_id;
	long			compile_count; //protected by coder_lock
	t_ms			last_compile; //protected by coder_lock
	t_mutex			coder_lock; //avoid data race of monitor and coder
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	pthread_t		thread_id;
	unsigned long	request_seq; //FIFO
	t_ms			burnout_deadline; //EDF
	t_data			*data;
}	t_coder;

typedef struct s_data
{
	t_ms			number_of_coders;
	t_ms			time_to_burnout;
	t_ms			time_to_compile;
	t_ms			time_to_debug;
	t_ms			time_to_refactor;
	long			number_of_compiles_required;
	t_ms			dongle_cooldown;
	t_schedule		scheduler;
	t_ms			start_time;
	bool			end_simulation;
	t_coder			*coders; //array of coders
	t_dongle		*dongles; //array of dongles
	pthread_t		monitor;
	t_mutex			print_lock; //one thread prints at a time
	t_mutex			simulation_lock; //guards end_simulation (read/write)
	unsigned long	next_seq;
	t_mutex			seq_lock;
}	t_data;

/*error.c*/
void	error_exit(t_error error, const char *detail);

/*parsing.c*/
void	parse_input(t_data *data, char **av);

/*init.c*/
void	data_init(t_data *data);

/*time.c*/
t_ms	get_time_ms(void);
void	ms_to_timespec(t_ms ms, struct timespec *ts);
bool	is_stopped(t_data *data);
void	stop_simulation(t_data *data);
void	smart_sleep(t_data *data, t_ms duration);

/*log.c*/
void	print_status(t_coder *coder, const char *msg);
void	print_burnout(t_coder *coder);

/*clean.c*/
void	destroy_all(t_data *data, int dongles_ok, int coders_ok);
void	clean(t_data *data);

/*simulation_init.c*/
void	start_simulation(t_data *data);

/*heap.c*/
bool	heap_push(t_heap *heap, t_coder *coder);
t_coder	*heap_pop(t_heap *heap);

/*dongle_take.c*/
bool	take_both_dongles(t_coder *coder);

/*dongle_release.c*/
void	release_both_dongles(t_coder *coder);

/*routine.c*/
void	*coder_routine(void *arg);

/*monitor.c*/
void	wake_all_coders(t_data *data);
void	*monitor_routine(void *arg);

#endif
