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

	ts.tv_sec = time / 1000;
	ts.tv_nsec = (time % 1000) * 1000000;
	return ts;
}

int take_dongle(t_coder *coder, char side)
{
	t_dongle        *dongle;
    struct timespec ts;

	if (side == 'l')
		dongle = coder->dongle_left;
	else
		dongle = coder->dongle_right; // om korter te maken, deze eerste 4 regels kunnen in take_dongles en dan pointer naar dongle doorgeven aan deze
	pthread_mutex_lock(&dongle->lock);
	while ((dongle->in_use || dongle->available_at > get_time()) && !should_stop(coder->args))
	{
		if (dongle->in_use)
			pthread_cond_wait(&dongle->cond, &dongle->lock);
		else
        {
            ts = ms_to_timespec(dongle->available_at);
			pthread_cond_timedwait(&dongle->cond, &dongle->lock, &ts);//cond_timedwait omdat ie de mutex los laat, usleep doet dat niet
        }
    }
	if (should_stop(coder->args))
    {
		pthread_mutex_unlock(&dongle->lock);
        return (0);
    }
	dongle->in_use = 1;
	pthread_mutex_unlock(&dongle->lock);
	return (1);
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

int take_dongles(t_coder *coder)
{
    char    first;
    char    second;

    if ((coder->number % 2) == 1)
	{
		first = 'l';
		second = 'r';
	}
	else
	{
		first = 'r';
		second = 'l';
	}
    if (!take_dongle(coder, first))
        return (0);
    if (!take_dongle(coder, second))
    {
        release_dongle(coder, first);
        return (0);
    }
    return (1);
}

void compile(t_coder *coder)
{
    int compile_time;

    compile_time = coder->args->time_to_compile * 1000;
    usleep(compile_time);
}

void debug(t_coder *coder)
{
    int debug_time;

    debug_time = coder->args->time_to_debug * 1000;
    usleep(debug_time);
}

void refactor(t_coder *coder)
{
    int refactor_time;

    refactor_time = coder->args->time_to_refactor * 1000;
    usleep(refactor_time);
}

void *coder_routine(void * arg)
{
	t_coder	*coder;
	
	coder = (t_coder *)arg;
	while (!should_stop(coder->args))
	{
		if (!take_dongles(coder))
            break;
        coder->last_compile = get_time();
		compile(coder); // misschien ook met een return value? of zet should_stop in print functie, dat ie de dingen hierna gewoon niet print als ie al moet stoppen
		release_dongle(coder, 'l');
		release_dongle(coder, 'r');
		debug(coder);
		refactor(coder);
	}
	return (NULL);
}
