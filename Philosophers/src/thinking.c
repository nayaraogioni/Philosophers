/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thinking.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 16:35:59 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 16:36:15 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	thinking(t_philo *philo, bool pre_simulation)
{
	long	time_to_think;
	long	time_to_sleep;
	long	time_to_eat;

	if (!pre_simulation)
		write_status(THINKING, philo, DEBUG_MODE);
	if (philo->data->p_nbr % 2 == 0)
		return ;
	time_to_eat = philo->data->time_to_eat;
	time_to_sleep = philo->data->time_to_sleep;
	time_to_think = (time_to_eat * 2) - time_to_sleep;
	if (time_to_think < 0)
		time_to_think = 0;
	my_usleep(time_to_think * 0.42, philo->data);
}
