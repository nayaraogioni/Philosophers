/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nogioni- <nogioni-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:28:45 by nogioni-          #+#    #+#             */
/*   Updated: 2025/05/16 15:47:11 by nogioni-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static	const char	*check_input(const char *str)
{
	int	len;
	int	i;

	len = 0;
	i = 0;
	while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n')
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
		error_exit("ERROR: The number is not valid.");
	if (str[i] < '0' || str[i] > '9')
		error_exit("ERROR: The input is not a valid digit.");
	while (str[i] >= '0' && str[i] <= '9')
	{
		i++;
		len++;
	}
	if (len > 10)
		error_exit("ERROR: The input is > INT_MAX.");
	return (&str[i - len]);
}

static long	ft_atol(const char *str)
{
	long	result;
	int		i;

	result = 0;
	i = 0;
	str = check_input(str);
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = (result * 10) + (str[i] - '0');
		i++;
	}
	if (result > INT_MAX)
		error_exit("ERROR: The input is > INT_MAX.");
	return (result);
}

int	arg_check(t_data *data, char **av)
{
	data->p_nbr = ft_atol(av[1]);
	data->time_to_die = ft_atol(av[2]) * 1000;
	data->time_to_eat = ft_atol(av[3]) * 1000;
	data->time_to_sleep = ft_atol(av[4]) * 1000;
	if (data->time_to_die < 60000
		|| data->time_to_eat < 60000 || data->time_to_sleep < 60000)
		error_exit("The timestamps must be greater than 60ms.");
	if (av[5])
		data->nbr_limit_meals = ft_atol(av[5]);
	else
		data->nbr_limit_meals = -1;
	return (0);
}
