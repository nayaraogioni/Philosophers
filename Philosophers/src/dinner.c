/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:34:05 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 18:21:20 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	*lonely_philo(void	*arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_all_threads(philo->data);
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILISECOND));
	increase_long(&philo->data->data_mutex, &philo->data->threads_running_nbr);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	while (!simulation_finished(philo->data))
		usleep(200);
	return (NULL);
}

static void	eat(t_philo *philo)
{
	mtx_opcode_handle(&philo->first_fork->fork, LOCK);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	mtx_opcode_handle(&philo->second_fork->fork, LOCK);
	write_status(TAKE_SECOND_FORK, philo, DEBUG_MODE);
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILISECOND));
	mtx_opcode_handle(&philo->philo_mutex, LOCK);
	philo->meals_eaten++;
	write_status(EATING, philo, DEBUG_MODE);
	if (philo->data->nbr_limit_meals > 0
		&& philo->meals_eaten == philo->data->nbr_limit_meals)
		philo->full = true;
	mtx_opcode_handle(&philo->philo_mutex, UNLOCK);
	my_usleep(philo->data->time_to_eat, philo->data);
	mtx_opcode_handle(&philo->first_fork->fork, UNLOCK);
	mtx_opcode_handle(&philo->second_fork->fork, UNLOCK);
}

void	*dinner_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_threads(philo->data);
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILISECOND));
	increase_long(&philo->data->data_mutex, &philo->data->threads_running_nbr);
	desync_philos(philo);
	while (!simulation_finished(philo->data))
	{
		if (philo->full)
			break ;
		eat(philo);
		write_status(SLEEPING, philo, DEBUG_MODE);
		my_usleep(philo->data->time_to_sleep, philo->data);
		thinking(philo, false);
	}
	return (NULL);
}

static void	start_dinner(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->p_nbr)
	{
		thread_opcode_handle(&data->philos[i].thread, dinner_simulation,
			&data->philos[i], CREATE);
	}
}

void	dinner_start(t_data *data)
{
	int	i;

	i = -1;
	if (data->nbr_limit_meals == 0)
	{
		set_bool(&data->data_mutex, &data->end_simulation, true);
		return ;
	}
	else if (data->p_nbr == 1)
		thread_opcode_handle(&data->philos[0].thread, lonely_philo,
			&data->philos[0], CREATE);
	else
		start_dinner(data);
	thread_opcode_handle(&data->monitor, monitor_dinner, data, CREATE);
	data->start_simulation = gettime(MILISECOND);
	set_bool(&data->data_mutex, &data->all_threads_ready, true);
	i = -1;
	while (++i < data->p_nbr)
	{
		thread_opcode_handle(&data->philos[i].thread, NULL, NULL, JOIN);
	}
	set_bool(&data->data_mutex, &data->end_simulation, true);
	thread_opcode_handle(&data->monitor, NULL, NULL, JOIN);
}
