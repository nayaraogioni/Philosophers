#include "philosophers.h"

int	main(int ac, char **av)
{
	t_data	data;

	if (ac == 5 || ac == 6)
	{
		arg_check(&data, av);
		data_init(&data);
		dinner_start(&data);
		clean(&data);
	}
	else
		error_exit("Wrong input. \
		The input must be: './a.out 5 800 200 200 [5]'.");
	return (0);
}
