/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:41:59 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 16:06:10 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	assign_forks(t_philo *philo, t_fork *forks, int philo_pos)
{
	int	philo_nbr;

	philo_nbr = philo->data->p_nbr;
	philo->first_fork = &forks[(philo_pos + 1) % philo_nbr];
	philo->second_fork = &forks[philo_pos];
	if (philo->p_id % 2 == 0)
	{
		philo->first_fork = &forks[philo_pos];
		philo->second_fork = &forks[(philo_pos + 1) % philo_nbr];
	}
}

static	void	philo_init(t_data *data)
{
	int		i;
	t_philo	*philo;

	i = 0;
	while (i < data->p_nbr)
	{
		philo = data->philos + i;
		philo->p_id = i + 1;
		philo->full = false;
		philo->meals_eaten = 0;
		philo->data = data;
		philo->last_meal_time = 0;
		mtx_opcode_handle(&philo->philo_mutex, INIT);
		assign_forks(philo, data->forks, i);
		set_long(&philo->philo_mutex, &philo->last_meal_time,
			gettime(MILISECOND));
		i++;
	}
}

void	data_init(t_data *data)
{
	int	i;

	i = 0;
	data->all_threads_ready = false;
	data->end_simulation = false;
	data->threads_running_nbr = 0;
	data->philos = malloc(sizeof(t_philo) * data->p_nbr);
	if (!data->philos)
		error_exit("Memory allocation failed for philosophers");
	mtx_opcode_handle(&data->data_mutex, INIT);
	mtx_opcode_handle(&data->write_mutex, INIT);
	data->forks = malloc(sizeof(t_fork) * data->p_nbr);
	if (!data->forks)
		error_exit("Memory allocation failed for forks");
	while (i < data->p_nbr)
	{
		mtx_opcode_handle(&data->forks[i].fork, INIT);
		data->forks[i].fork_id = i;
		i++;
	}
	philo_init(data);
}
