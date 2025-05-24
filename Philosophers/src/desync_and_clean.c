/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   desync_and_clean.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:40:53 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 15:46:28 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	clean(t_data *data)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < data->p_nbr)
	{
		philo = data->philos + i;
		mtx_opcode_handle(&philo->philo_mutex, DESTROY);
		mtx_opcode_handle(&data->forks[i].fork, DESTROY);
		i++;
	}
	mtx_opcode_handle(&data->write_mutex, DESTROY);
	mtx_opcode_handle(&data->data_mutex, DESTROY);
	free(data->forks);
	free(data->philos);
}

void	desync_philos(t_philo *philo)
{
	if (philo->data->p_nbr % 2 == 0)
	{
		if (philo->p_id % 2 == 0)
			my_usleep(30000, philo->data);
	}
	else
	{
		if (philo->p_id % 2 != 0)
			thinking(philo, true);
	}
}
