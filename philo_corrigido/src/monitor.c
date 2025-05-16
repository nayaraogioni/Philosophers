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
	wait_all_threads(data);
	// make sure all philo running
	// spinlock until all thread run
	while (!simulation_finished(data))
	{
		i = -1;
		int	full_count = 0;
		while (++i < data->p_nbr && !simulation_finished(data))
		{
			t_philo *p = &data->philos[i];
			if (philo_died(p))
			{
				set_bool(&data->data_mutex, &data->end_simulation, true);
				write_status(DIED, p, DEBUG_MODE);
			}
			else if (get_bool(&p->philo_mutex, &p->full))
				full_count++;
			usleep(100);
		}

		if (data->nbr_limit_meals > 0 && full_count == data->p_nbr)
			set_bool(&data->data_mutex, &data->end_simulation, true);
	}
	return (NULL);
}
