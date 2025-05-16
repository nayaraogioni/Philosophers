#include "philosophers.h"

/*
	SPINLOCK to sync philos start
*/

void	wait_all_threads(t_data *data)
{
	while (!(get_bool(&data->data_mutex, &data->all_threads_ready)))
		usleep(100);
}

/* MONITOR busy waits until all  threads are  running */

bool	all_threads_running(t_mtx *mutex, long *threads, long philo_nbr)
{
	bool	ret;

	ret = false;
	mtx_opcode_handle(mutex, LOCK);
	if (*threads == philo_nbr)
		ret = true;
	mtx_opcode_handle(mutex, UNLOCK);
	return (ret);
}
/* increase threads that are running to synchro with the monitor */

void	increase_long(t_mtx *mutex, long *value)
{
	mtx_opcode_handle(mutex, LOCK);
	(*value)++;
	mtx_opcode_handle(mutex, UNLOCK);

}


/*

gettimeofday
time_code -> SECONDS MILISECONDS MICROSECONDS

*/

long	gettime(t_time_code time_code)
{
	struct	timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		error_exit("Gettimeofday failed.");
	if (time_code == SECOND)
		return (tv.tv_sec + (tv.tv_usec / 1000000));
	else if (time_code == MILISECOND)
		return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
	else if (time_code == MICROSECOND)
		return ((tv.tv_sec * 1000000) + tv.tv_usec);
	else
		error_exit("Wrong input to gettime.");
	return (-1);
}
/* precise usleep */

void	my_usleep(long usec, t_data *data)
{
	long	start;
	long	time_elapsed;
	long	time_remaining;

	start = gettime(MICROSECOND);
	while (usec > gettime(MICROSECOND) - start)
	{
		if (simulation_finished(data))
			break ;
		time_elapsed = gettime(MICROSECOND) - start;
		time_remaining = usec - time_elapsed;
		if (time_remaining > 1000) // to get a spinlock threshold
			usleep(time_remaining / 2);
		else
		{
			while (usec > gettime(MICROSECOND) - start)
			    usleep(50);  // ou 42 microsegundos, evita busy wait
		}
	}
}
