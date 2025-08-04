/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhassna <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 02:31:43 by zhassna           #+#    #+#             */
/*   Updated: 2025/07/25 00:26:06 by zhassna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	create_join_threads(t_data *data, t_philo *philo)
{
	int			i;
	pthread_t	moni_thread;

	i = 0;
	data->start = get_time();
	while (i < data->num_of_philos)
	{
		philo[i].ate_stamp = get_time();
		pthread_create(&philo[i].thread, NULL, routine, &philo[i]);
		i++;
	}
	pthread_create(&moni_thread, NULL, monitoring_ma, philo);
	pthread_join(moni_thread, NULL);
	i = 0;
	while (i < data->num_of_philos)
		pthread_join(philo[i++].thread, NULL);
}

void	one_philo(t_philo *philo, t_data *data)
{
	pthread_mutex_lock(&data->forks[philo->right_fork]);
	ft_message(philo, "has taken a fork", false);
	while (1)
	{
		if (check_for_death(data))
			break ;
	}
	pthread_mutex_unlock(&data->forks[philo->right_fork]);
}

void	clean_up_data(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos)
	{
		pthread_mutex_destroy(&data->forks[i++]);
		pthread_mutex_destroy(&data->philos[i].is_eating_lock);
	}
	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->death_lock);
	pthread_mutex_destroy(&data->done_eating_count_lock);
	free(data->forks);
}

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}
