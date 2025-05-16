#include "philosophers.h"

/* the same as write just with more info helping with debugging */

static void	write_status_debug(t_philo_status status, t_philo *philo, long time_elapsed)
{
	if (status == TAKE_FIRST_FORK && !(simulation_finished(philo->data)))
		printf("%6ld" " %d has taken the first fork\n"
			"\t\t\tn " "[ %d ]\n", time_elapsed, philo->p_id, philo->first_fork->fork_id);
	else if (status == TAKE_SECOND_FORK && !(simulation_finished(philo->data)))
		printf("%6ld" " %d has taken the second fork\n"
			"\t\t\tn " "[ %d ]\n", time_elapsed, philo->p_id, philo->first_fork->fork_id);
	else if (status == EATING && !(simulation_finished(philo->data)))
		printf("%6ld" "%d is eating\n"
			"\t\t\tn " "[ %d ]\n", time_elapsed, philo->p_id, philo->meals_eaten);
	else if (status == SLEEPING && !(simulation_finished(philo->data)))
		printf("%6ld" "%d is sleeping\n", time_elapsed, philo->p_id);
	else if (status == THINKING && !(simulation_finished(philo->data)))
		printf("%6ld" "%d is thinking\n", time_elapsed, philo->p_id);
	else if (status == DIED)
		printf("%6ld" "%d died\n", time_elapsed, philo->p_id);
}


/* 
	time_ms  p_id  action
	thread_safe
	write mutex

*/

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