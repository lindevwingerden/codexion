/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   coder_routine.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: lvan-win <lvan-win@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/11/28 16:37:24 by lvan-win      #+#    #+#                 */
/*   Updated: 2026/11/28 16:37:24 by lvan-win      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

# include "codexion.h"

struct timespec ms_to_timespec(long time)
{
	struct timespec	ts;

	ts.tv_sec = dongle->available_at / 1000;
	ts.tv_nsec = (dongle->available_at % 1000) * 1000000;
	return ts;
}

int take_dongle(t_coder *coder, char side)
{
	t_dongle		*dongle;
	struct timespec	ts;

	if (side == 'l')
		dongle = coder->dongle_left;
	else
		dongle = coder->dongle_right;
	pthread_mutex_lock(&dongle->lock);
	while ((dongle->in_use || dongle->available_at > get_time) && !should_stop(coder->args))
	{
		if (dongle->in_use)
			pthread_cond_wait(&dongle->cond, &dongle->lock);
		else
			pthread_cond_timedwait(&dongle->cond, &dongle->lock, ms_to_timespec(dongle->available_at));
	}
	if (should_stop(coder->args))
		return 0;
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->lock);
	return 1;
}

void release_dongle(t_coder *coder, char side)
{
	t_dongle	*dongle;

	if (side == 'l')
		dongle = coder->dongle_left;
	else
		dongle = coder->dongle_right;
	pthread_mutex_lock(&dongle->lock);
	dongle->in_use = 0;
	dongle->available_at = get_time() + coder->args->dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
}

void *coder_routine(void * arg)
{
	t_coder	*coder;
	
	coder = (t_coder *)arg;
	while (!should_stop(coder->args))
	{
		if ((coder->number % 2) == 1)
		{
			take_dongle(coder, 'l');
			take_dongle(coder, 'r');
		}
		else
		{
			take_dongle(coder, 'r');
			take_dongle(coder, 'l');
		}
		compile(coder);
		coder->last_compile = get_time() - coder->args->start_time;
		release_dongle(coder, 'l');
		release_dongle(coder, 'r');
		debug(coder);
		refactor(coder);
	}
	// misschien nog iets om deze coder te laten stoppen?
	// of gebeurt dat automatisch omdat dit afgelopen is en ze dan joinen?
	return NULL;
}
