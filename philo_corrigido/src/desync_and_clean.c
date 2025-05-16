#include "philosophers.h"

void	clean(t_data *data)
{
	t_philo	*philo;
	int	i;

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
/*
	to make the system FAIR
*/

void	desync_philos(t_philo *philo)
{
	if (philo->data->p_nbr % 2 == 0)
	{
		if (philo->p_id % 2 == 0)
			my_usleep(30000, philo->data); // 30 milisec. porque é a metade do tempo minimo que se pode passar para o sistema (minimo é 60 milisec)
	}
	else
	{
		if (philo->p_id % 2 != 0)
			thinking(philo, true);
	}
}
