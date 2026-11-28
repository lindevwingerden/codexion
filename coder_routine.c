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

void take_dongle_left(t_coder *coder)
{
	t_dongle	*dongle;

	dongle = coder->dongle_left;
	pthread_mutex_lock(&dongle->lock);
	if dongle->in_use
		// pthread_cond_wait
		// dit nog verder schrijven
}

void *coder_routine(void * arg)
{
	t_coder	*coder;
	
	coder = (t_coder *)arg;
	while (!should_stop(coder->args))
	{
		if ((coder->number % 2) == 1)
		{
			take_dongle_left(coder);
			take_dongle_right(coder);
		}
		else
		{
			take_dongle_right(coder);
			take_dongle_left(coder);
		}
		compile(coder);
		coder->last_compile = get_time() - coder->args->start_time;
		// release_dongle_left
		// release_dongle_right
		debug(coder);
		refactor(coder);
	}
	// misschien nog iets om deze coder te laten stoppen?
	// of gebeurt dat automatisch omdat dit afgelopen is en ze dan joinen?
	return NULL;
}
