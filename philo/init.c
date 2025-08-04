/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhassna <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 02:25:20 by zhassna           #+#    #+#             */
/*   Updated: 2025/07/24 03:06:37 by zhassna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_data(t_data *data, char **av, int ac)
{
	int	i;

	i = 0;
	data->num_of_philos = my_atoi(av[1]);
	data->time_to_die = my_atoi(av[2]);
	data->time_to_eat = my_atoi(av[3]);
	data->time_to_sleep = my_atoi(av[4]);
	data->repeat_t = 0;
	if (ac == 6)
		data->repeat_t = my_atoi(av[5]);
	data->is_dead = false;
	data->all_have_eaten = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_of_philos);
	if (!data->forks)
		return (1);
	while (i < data->num_of_philos)
		pthread_mutex_init(&data->forks[i++], NULL);
	pthread_mutex_init(&data->print_lock, NULL);
	pthread_mutex_init(&data->death_lock, NULL);
	pthread_mutex_init(&data->done_eating_count_lock, NULL);
	data->philos = NULL;
	return (0);
}

int	init_philo(t_philo **philos, t_data *data)
{
	int	i;

	*philos = malloc(sizeof(t_philo) * data->num_of_philos);
	if (!*philos)
		return (1);
	data->philos = *philos;
	i = 0;
	while (i < data->num_of_philos)
	{
		(*philos)[i].id = i + 1;
		(*philos)[i].left_fork = i;
		(*philos)[i].right_fork = (i + 1) % data->num_of_philos;
		(*philos)[i].meals_ate = 0;
		(*philos)[i].ate_stamp = 0;
		(*philos)[i].last_meal = 0;
		(*philos)[i].has_reported_full = false;
		(*philos)[i].data = data;
		pthread_mutex_init(&(*philos)[i].is_eating_lock, NULL);
		i++;
	}
	return (0);
}

int	is_input_valid(int ac, char **av)
{
	int	i;
	int	j;

	i = 1;
	while (i < ac)
	{
		j = 0;
		if (!av[i] || av[i][0] == '\0')
			return (1);
		while (av[i][j])
		{
			if (!(av[i][j] >= '0' && av[i][j] <= '9'))
				return (1);
			j++;
		}
		if (my_atoi(av[i]) == 0 && i < 5)
			return (1);
		i++;
	}
	return (0);
}

int	my_atoi(char *av)
{
	int		i;
	long	result;

	i = 0;
	result = 0;
	while (av[i])
	{
		result = (av[i] - '0') + (result * 10);
		if (result > INT_MAX)
			return (0);
		i++;
	}
	return (result);
}
