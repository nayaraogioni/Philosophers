/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:29:46 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 16:22:06 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	error_exit(const char	*error)
{
	printf("%s\n", error);
	exit(EXIT_FAILURE);
}

static void	handle_mtx_error(int status, t_mtx_thread_opcode opcode)
{
	if (status == 0)
		return ;
	if (status == EINVAL && (opcode == LOCK || opcode == UNLOCK))
		error_exit("The value specified by mutex is not valid.");
	else if (status == EINVAL && (opcode == INIT || opcode == DESTROY))
		error_exit("The value specified by attr is not valid.");
	else if (status == EDEADLK)
		error_exit("The current thread already owns the mutex, and the mutex \
		has a kind attribute of __MUTEX_NONRECURSIVE.");
	else if (status == EAGAIN)
		error_exit("The mutex could not be acquired because the maximum number \
		of recursive locks for mutex has been exceeded. This errno will only \
        occur in the shared path.");
	else if (status == EPERM)
		error_exit("The current thread does not own the mutex.");
	else if (status == EBUSY)
		error_exit("Detected an attempt to re-initialize the object referenced \
		by mutex, a previously initialized, but not yet destroyed, mutex.");
	else if (status == ENOMEM)
		error_exit("There is not enough memory to acquire a lock.");
}

void	mtx_opcode_handle(t_mtx *mutex, t_mtx_thread_opcode opcode)
{
	if (LOCK == opcode)
		handle_mtx_error(pthread_mutex_lock(mutex), opcode);
	else if (UNLOCK == opcode)
		handle_mtx_error(pthread_mutex_unlock(mutex), opcode);
	else if (INIT == opcode)
		handle_mtx_error(pthread_mutex_init(mutex, NULL), opcode);
	else if (DESTROY == opcode)
		handle_mtx_error(pthread_mutex_destroy(mutex), opcode);
	else
		error_exit("Wrong opcode for mutex handle.");
}

static void	handle_thread_error(int status, t_mtx_thread_opcode opcode)
{
	if (status == 0)
		return ;
	if (status == EAGAIN)
		error_exit("The system lacked the necessary resources to create the \
		new thread.");
	else if (status == EINVAL && opcode == CREATE)
		error_exit("The pthread_create service was requested in a \
		multiprocess/multiuser process.");
	else if (status == EINVAL && (opcode == JOIN || opcode == DETACH))
		error_exit("The value that was specified by thread ID is not valid; \
		it does not contain a value that is consistent with thread IDs managed \
		by the system.");
	else if (status == EDEADLK)
		error_exit("A deadlock was detected; or the value specified by thread \
		ID refers to the calling thread. ");
	else if (status == EINTR)
		error_exit("The calling process received a signal before the \
		completion of an errupted by a signal.");
	else if (status == ESRCH)
		error_exit("The value that was specified by thread ID does not \
		refer to a thread that is undetached.");
	else if (status == ENOMEM)
		error_exit("There is not enough memory to acquire a lock.");
}

void	thread_opcode_handle(pthread_t *thread, void *(*foo)(void *),
						void *data, t_mtx_thread_opcode opcode)
{
	if (opcode == CREATE)
		handle_thread_error(pthread_create(thread, NULL, foo, data), opcode);
	else if (opcode == JOIN)
		handle_thread_error(pthread_join(*thread, NULL), opcode);
	else if (opcode == DETACH)
		handle_thread_error(pthread_detach(*thread), opcode);
	else
		error_exit("Wrong opcode for thread handle. \
	Use <CREATE>  <JOIN>  <DETACH>.");
}
