/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:27:22 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 16:29:19 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <pthread.h>
#include <stdbool.h>
#include <limits.h>
#include <errno.h>

#define DEBUG_MODE	0

// STRUCTS

typedef pthread_mutex_t	t_mtx;
typedef struct s_data	t_data;
typedef struct s_fork
{
	pthread_mutex_t	fork;
	int				fork_id;
}	t_fork;

typedef struct s_philosopher
{
	int			p_id;
	bool		full;
	long		last_meal_time;
	int			meals_eaten;
	pthread_t	thread;
	t_mtx		philo_mutex;
	t_fork		*first_fork;
	t_fork		*second_fork;
	t_data		*data;
}	t_philo;

/* OPCODE for mutex and thread functions */

typedef enum e_mtx_thread_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
}	t_mtx_thread_opcode;

/* CODES for gettime */

typedef enum e_time_code
{
	SECOND,
	MILISECOND,
	MICROSECOND,
}	t_time_code;

/* PHILO states */

typedef enum e_philo_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FIRST_FORK,
	TAKE_SECOND_FORK,
	DIED,
}	t_philo_status;

typedef struct s_data
{
	long		p_nbr;
	long		time_to_die;
	long		time_to_eat;
	long		time_to_sleep;
	long		nbr_limit_meals;
	long		start_simulation;
	bool		end_simulation;
	bool		all_threads_ready;
	long		threads_running_nbr;
	pthread_t	monitor;
	t_mtx		data_mutex;
	t_mtx		write_mutex;
	t_fork		*forks;
	t_philo		*philos;
}	t_data;

// UTILS
void	error_exit(const char	*error);
void	mtx_opcode_handle(t_mtx *mutex, t_mtx_thread_opcode opcode);
void	thread_opcode_handle(pthread_t *thread, void *(*foo)(void *),
			void *data, t_mtx_thread_opcode opcode);
// ARG CHECK
int		arg_check(t_data *data, char **av);
// INIT
void	data_init(t_data *data);
bool	simulation_finished(t_data *data);
// GETTERS SETTERS
void	set_long(t_mtx *mutex, long *dest, long value);
long	get_long(t_mtx *mutex, long *value);
bool	get_bool(t_mtx *mutex, bool *value);
void	set_bool(t_mtx *mutex, bool *dest, bool value);
// UTILS 2
void	wait_all_threads(t_data *data);
long	gettime(t_time_code time_code);
void	my_usleep(long usec, t_data *data);
bool	all_threads_running(t_mtx *mutex, long *threads, long philo_nbr);
void	increase_long(t_mtx *mutex, long *value);
// WRITE
void	write_status(t_philo_status status, t_philo *philo, bool debug);
// DINNER
void	dinner_start(t_data *data);
void	*dinner_simulation(void *data);
void	*lonely_philo(void	*arg);
void	thinking(t_philo *philo, bool pre_simulation);
// MONITOR
void	*monitor_dinner(void *dinner_data);
// CLEAN
void	clean(t_data *data);
void	desync_philos(t_philo *philo);
