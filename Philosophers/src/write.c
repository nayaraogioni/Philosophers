/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:33:20 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 18:23:34 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	write_status_debug(t_philo_status status, t_philo *philo,
long time_elapsed)
{
	if (status == TAKE_FIRST_FORK && !(simulation_finished(philo->data)))
		printf("%-6ld" "%d has taken the first fork\n"
			"\t\t\tn " "[ %d ]\n", time_elapsed, philo->p_id, \
			philo->first_fork->fork_id);
	else if (status == TAKE_SECOND_FORK && !(simulation_finished(philo->data)))
		printf("%-6ld" "%d has taken the second fork\n"
			"\t\t\tn " "[ %d ]\n", time_elapsed, philo->p_id, \
			philo->second_fork->fork_id);
	else if (status == EATING && !(simulation_finished(philo->data)))
		printf("%-6ld" "%d is eating\n"
			"\t\t\t" "[ meals eaten: %d ]\n", time_elapsed, philo->p_id, \
			philo->meals_eaten);
	else if (status == SLEEPING && !(simulation_finished(philo->data)))
		printf("%-6ld" "%d is sleeping\n", time_elapsed, philo->p_id);
	else if (status == THINKING && !(simulation_finished(philo->data)))
		printf("%-6ld" "%d is thinking\n", time_elapsed, philo->p_id);
	else if (status == DIED)
		printf("%-6ld" "%d died\n", time_elapsed, philo->p_id);
}

void	write_status(t_philo_status status, t_philo *philo, bool debug)
{
	long	time_elapsed;

	time_elapsed = gettime(MILISECOND) - philo->data->start_simulation;
	if (philo->full)
		return ;
	mtx_opcode_handle(&philo->data->write_mutex, LOCK);
	if (debug)
		write_status_debug(status, philo, time_elapsed);
	else
	{
		if ((status == TAKE_FIRST_FORK || status == TAKE_SECOND_FORK) \
				&& !(simulation_finished(philo->data)))
			printf("%-6ld" "%d has taken a fork\n", time_elapsed, philo->p_id);
		else if (status == EATING && !(simulation_finished(philo->data)))
			printf("%-6ld" "%d is eating\n", time_elapsed, philo->p_id);
		else if (status == SLEEPING && !(simulation_finished(philo->data)))
			printf("%-6ld" "%d is sleeping\n", time_elapsed, philo->p_id);
		else if (status == THINKING && !(simulation_finished(philo->data)))
			printf("%-6ld" "%d is thinking\n", time_elapsed, philo->p_id);
		else if (status == DIED)
			printf("%-6ld" "%d died\n", time_elapsed, philo->p_id);
	}
	mtx_opcode_handle(&philo->data->write_mutex, UNLOCK);
}
