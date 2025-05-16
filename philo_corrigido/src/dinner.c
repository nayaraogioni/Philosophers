#include "philosophers.h"

/*
	THINKING ROUTINE 
	TO DO
*/
void	thinking(t_philo *philo, bool pre_simulation)
{
	long	time_to_think;
	long	time_to_sleep;
	long	time_to_eat;

	if (!pre_simulation)
		write_status(THINKING, philo, DEBUG_MODE);
	// if the system is even (par) WE DONT CARE its already fair
	if (philo->data->p_nbr % 2 == 0)
		return ;
	// ODD not always fair
	time_to_eat = philo->data->time_to_eat;
	time_to_sleep = philo->data->time_to_sleep;
	time_to_think = (time_to_eat * 2) - time_to_sleep; // possible time to think available
	if (time_to_think < 0)
		time_to_think = 0;
	// controle 
	my_usleep(time_to_think * 0.42, philo->data); // to try and avoid a philo eating 2 times in a row
}

/*
	same algorithm of the normal philosopher, just:
	- fake lock the fork
	- sleep until the monitor will bust it 

*/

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


/* 
	eat routine
	1. grab the forks 
	2. actual eating: write eat, update last meal, update meals counter
		eventually bool full
	3. release the forks
*/

static void	eat(t_philo *philo)
{
	mtx_opcode_handle(&philo->first_fork->fork, LOCK);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	mtx_opcode_handle(&philo->second_fork->fork, LOCK);
	write_status(TAKE_SECOND_FORK, philo, DEBUG_MODE);

	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILISECOND));

	mtx_opcode_handle(&philo->philo_mutex, LOCK);
	philo->meals_eaten++;
	if (philo->data->nbr_limit_meals > 0
		&& philo->meals_eaten == philo->data->nbr_limit_meals)
		philo->full = true;
	mtx_opcode_handle(&philo->philo_mutex, UNLOCK);

	write_status(EATING, philo, DEBUG_MODE);
	my_usleep(philo->data->time_to_eat, philo->data);

	mtx_opcode_handle(&philo->first_fork->fork, UNLOCK);
	mtx_opcode_handle(&philo->second_fork->fork, UNLOCK);
}


/*
wait all philos, synchro start
endless loop philo
*/
void	*dinner_simulation(void *data)
{
	t_philo *philo;

	philo = (t_philo *)data;
	// spinlock
	wait_all_threads(philo->data); 

	// set last meal time
	set_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MILISECOND));

	increase_long(&philo->data->data_mutex, &philo->data->threads_running_nbr); // to do
	// HERE i want to dessincronizar os philos, vou fazer um philo
	// seja par ou impar, esperar por um tempo personalizado para ter uma 
	// sincronização perfeita quando for começar para ter um sistema justo

	desync_philos(philo); // to do
	while (!simulation_finished(philo->data))
	{
		if (philo->full) // to do
			break ;
		eat(philo);
		write_status(SLEEPING, philo, DEBUG_MODE);
		my_usleep(philo->data->time_to_sleep, philo->data);
		thinking(philo, false);
	}
	return (NULL);
}

/*
./philo 5 800 200 200 [5]

1) if 0 meals, return [0]
2) if only 1 philo -> ad hoc function
3) Create all threads, all philos
4) Create a monitor thread (searching for dead philos)
5) Synchronize the beggining of the simulation 
		because every time we pthread_create, the philos starts running WE DONT WANT THAT!
		SO we must synchronize so every philo start running simultaneously
6) JOIN Everyone
*/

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
		thread_opcode_handle(&data->philos[0].thread, lonely_philo, &data->philos[0], CREATE); // TO DO
	else
	{
		while (++i < data->p_nbr)
			thread_opcode_handle(&data->philos[i].thread, dinner_simulation, &data->philos[i], CREATE);
	}
	// MONITOR
	thread_opcode_handle(&data->monitor, monitor_dinner, data, CREATE); // TO DO
	// now all threads are ready
	// start os simulation
	data->start_simulation = gettime(MILISECOND);
	set_bool(&data->data_mutex, &data->all_threads_ready, true);
	i = -1;
	while (++i < data->p_nbr)
		thread_opcode_handle(&data->philos[i].thread, NULL, NULL, JOIN);
	// If we manage to reach this line, all philos are FULL!
	set_bool(&data->data_mutex, &data->end_simulation, true);
	thread_opcode_handle(&data->monitor, NULL, NULL, JOIN);
}