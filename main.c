/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   main.c                                             :+:    :+:            */
/*                                                     +:+                    */
/*   By: lvan-win <lvan-win@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/25 15:13:14 by lvan-win      #+#    #+#                 */
/*   Updated: 2026/11/25 15:13:14 by lvan-win      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	init_mutexes(t_args	*args)
{
	pthread_mutex_init(&args->stop_lock, NULL);
}

void	destroy_mutexes(t_args *args)
{
	int	i;
	int	n;
	
	pthread_mutex_destroy(&args->stop_lock);
	i = 0;
	n = args->number_of_coders;
	while (i < n)
	{
		pthread_mutex_destroy(&args->dongles[i].lock);
		pthread_cond_destroy(&args->dongles[i].cond);
        i++;
	}
}

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	should_stop(t_args *args)
{
	int	result;

	pthread_mutex_lock(&args->stop_lock);
	result = args->stop;
	pthread_mutex_unlock(&args->stop_lock);
	return (result);
}

void monitor(t_coder *coders, t_args *args)
{
	int	i;
	
	while (!should_stop(args))
	{
		i = 0;
		while (i < args->number_of_coders)
		{
			if (coders[i].times_compiled >= args->number_of_compiles_required)
			{// misschien met times_compiled nog iets met mutexes doen?
				// stop goal achieved
				break;
			}
			if (get_time() - coders[i].last_compile >= args->time_to_burnout)
			{// misschien met last_compile nog iets met mutexes doen?
				// stop burnout
				break;
			}
			i++;
		}
		usleep(700)
	}
}

t_dongle *init_dongles(t_dongle *dongles, t_args *args)
{
	int	i;

	i = 0;
	while(i < args->number_of_coders)
	{
		dongles[i].in_use = 0;
		dongles[i].available_at = args->start_time;
		pthread_mutex_init(&dongles[i].lock, NULL);
		pthread_cond_init(&dongles[i].cond, NULL);
	}
	return dongles;
}

t_coder *init_coders(t_coder *coders, t_args *args)
{
	int	i;
	int	n;

	i = 0;
	n = args->number_of_coders;
	while (i < n)
	{
		coders[i].number = i + 1;
		coders[i].times_compiled = 0;
		coders[i].last_compile = args->start_time;
		coders[i].dongle_left = &args->dongles[i];
		coders[i].dongle_right = &args->dongles[(i + 1) % n];
		coders[i].args = args;
		pthread_create(&coders[i].thread, NULL, coder_routine, &coders[i]);
		i++;
	}
	return coders;
}

int main(int argc, char **argv)
{
	t_args		args;
	t_coder		*coders;
	t_dongle	*dongles;
	int			n;
	int			i;

	// parsing (losse file) parset de argumenten en geeft struct args terug
	memset(&args, 0, sizeof(args)); //
	args.number_of_coders = 2; //
	// uitzondering schrijven voor 1 coder
	n = args.number_of_coders;
	init_mutexes(&args);
	args.start_time = get_time();
	coders = malloc(sizeof(t_coder) * n);
	dongles = malloc(sizeof(t_dongle) * n);
	if (!coders | !dongles)
		return (1);
	dongles = init_dongles(dongles, &args);
	args.dongles = dongles;
	coders = init_coders(coders, &args);
	monitor(coders, &args);
	i = 0;
	while (i < args.number_of_coders)
	{
		pthread_join(coders[i].thread, NULL);
		i++;
	}
	free(coders);
	destroy_mutexes(&args);
	return 0;
}
