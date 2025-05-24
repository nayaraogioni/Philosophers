/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getters_setters.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:40:09 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 15:58:44 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	set_bool(t_mtx *mutex, bool *dest, bool value)
{
	mtx_opcode_handle(mutex, LOCK);
	*dest = value;
	mtx_opcode_handle(mutex, UNLOCK);
}

bool	get_bool(t_mtx *mutex, bool *value)
{
	bool	ret;

	mtx_opcode_handle(mutex, LOCK);
	ret = *value;
	mtx_opcode_handle(mutex, UNLOCK);
	return (ret);
}

long	get_long(t_mtx *mutex, long *value)
{
	long	ret;

	mtx_opcode_handle(mutex, LOCK);
	ret = *value;
	mtx_opcode_handle(mutex, UNLOCK);
	return (ret);
}

void	set_long(t_mtx *mutex, long *dest, long value)
{
	mtx_opcode_handle(mutex, LOCK);
	*dest = value;
	mtx_opcode_handle(mutex, UNLOCK);
}

bool	simulation_finished(t_data *data)
{
	return (get_bool(&data->data_mutex, &data->end_simulation));
}
