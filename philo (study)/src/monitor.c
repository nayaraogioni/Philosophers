#include "philosophers.h"

/* 
	se essa linha do tempo for maior que 
	  time_to_die, nos retornamos TRUE
	last meal__________________last_meal 
 
	TALVEZ O philo esteja cheio
*/

static bool	philo_died(t_philo *philo)
{
	long	time_elapsed;
	long	time_to_die;

	if (get_bool(&philo->philo_mutex, &philo->full))
		return (false);
	time_elapsed = gettime(MILISECOND) - get_long(&philo->philo_mutex, &philo->last_meal_time);
	time_to_die = philo->data->time_to_die / 1000; // converting back to miliseconds
	if (time_elapsed > time_to_die) 
		return (true);
	return (false);
}

void	*monitor_dinner(void *dinner_data)
{
	t_data	*data;
	int	i;

	data = (t_data *)dinner_data;
	i = -1;
	// make sure all philo running
	// spinlock until all thread run
	while (!(all_threads_running(&data->data_mutex, &data->threads_running_nbr, data->p_nbr)))
		;
	while (!simulation_finished(data))
	{
		i = -1;
		while (++i < data->p_nbr && !simulation_finished(data))
		{
			if (philo_died(data->philos + i)) // to do
			{
				set_bool(&data->data_mutex, &data->end_simulation, true);
				write_status(DIED, data->philos + i, DEBUG_MODE);
			}
		}
	}
	return (NULL);
}