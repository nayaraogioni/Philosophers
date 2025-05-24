/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:38:46 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 16:31:03 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static bool	philo_died(t_philo *philo)
{
	long	time_elapsed;
	long	time_to_die;

	if (get_bool(&philo->philo_mutex, &philo->full))
		return (false);
	time_elapsed = (gettime(MILISECOND) - get_long(&philo->philo_mutex,
				&philo->last_meal_time));
	time_to_die = philo->data->time_to_die / 1000;
	if (time_elapsed > time_to_die)
		return (true);
	return (false);
}

static void	monitor_loop(t_data	*data)
{
	int		i;
	t_philo	*p;
	int		full_count;

	while (!simulation_finished(data))
	{
		i = -1;
		full_count = 0;
		while (++i < data->p_nbr && !simulation_finished(data))
		{
			p = &data->philos[i];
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
}

void	*monitor_dinner(void *dinner_data)
{
	t_data	*data;

	data = (t_data *)dinner_data;
	wait_all_threads(data);
	monitor_loop(data);
	return (NULL);
}
