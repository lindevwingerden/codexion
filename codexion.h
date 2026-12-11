/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   codexion.h                                         :+:    :+:            */
/*                                                     +:+                    */
/*   By: lvan-win <lvan-win@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/20 17:45:42 by lvan-win      #+#    #+#                 */
/*   Updated: 2026/12/11 16:53:11 by lvan-win      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_args
{
	int				number_of_coders;
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
	char			*scheduler;
	long			start_time;
	int				stop;
	pthread_mutex_t	stop_lock;
	t_dongle		*dongles;
}	t_args;

typedef struct s_coder
{
	int			number;
	int			times_compiled;
	int			last_compile;
	t_dongle	*dongle_left;
	t_dongle	*dongle_right;
	pthread_t	thread;
	t_args		*args;
}	t_coder;

typedef struct s_dongle
{
	int				in_use;
	long			available_at;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
}	t_dongle;

// max 5 functions per file

// main.c
void		init_mutexes(t_args	*args);
void		destroy_mutexes(t_args *args);
long		get_time(void);
int			should_stop(t_args *args);
void		monitor(t_coder *coders, t_args *args);
t_dongle	*init_dongles(t_dongle *dongles, t_args *args);
t_coder		*init_coders(t_coder *coders, t_args *args);
int			main(int argc, char **argv); // deze uiteindelijk uit header weghalen?

// coder_routine.c
struct      timespec ms_to_timespec(long time);
int			take_dongle(t_coder *coder, char side);
void		release_dongle(t_coder *coder, char side);
int         take_dongles(t_coder *coder);
void		compile(t_coder *coder);
void		debug(t_coder *coder);
void		refactor(t_coder *coder);
void		*coder_routine(void * arg);

#endif