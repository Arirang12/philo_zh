/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhassna <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 12:05:06 by zhassna           #+#    #+#             */
/*   Updated: 2025/07/25 01:36:46 by zhassna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	choose_forks(t_philo *philo, t_data *data)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&data->forks[philo->right_fork]);
		ft_message(philo, "has taken a fork", false);
		pthread_mutex_lock(&data->forks[philo->left_fork]);
		ft_message(philo, "has taken a fork", false);
	}
	else
	{
		if (data->num_of_philos > 2)
			usleep(1000);
		pthread_mutex_lock(&data->forks[philo->left_fork]);
		ft_message(philo, "has taken a fork", false);
		pthread_mutex_lock(&data->forks[philo->right_fork]);
		ft_message(philo, "has taken a fork", false);
	}
}

int	ft_eating(t_philo *philo, t_data *data)
{
	if (check_for_death(data))
		return (1);
	choose_forks(philo, data);
	pthread_mutex_lock(&philo->is_eating_lock);
	philo->ate_stamp = get_time();
	pthread_mutex_unlock(&philo->is_eating_lock);
	ft_message(philo, "is eating", false);
	ft_sleep(data, data->time_to_eat);
	pthread_mutex_unlock(&data->forks[philo->right_fork]);
	pthread_mutex_unlock(&data->forks[philo->left_fork]);
	if (philo->data->repeat_t != 0)
		philo->meals_ate++;
	return (0);
}

int	ft_sleeping(t_philo *philo, t_data *data)
{
	if (check_for_death(data))
		return (1);
	ft_message(philo, "is sleeping", false);
	ft_sleep(data, philo->data->time_to_sleep);
	ft_message(philo, "is thinking", false);
	return (0);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->num_of_philos == 1)
		one_philo(philo, philo->data);
	while (1)
	{
		if (check_for_death(philo->data))
			return (NULL);
		if (ft_eating(philo, philo->data))
			return (NULL);
		if (ft_sleeping(philo, philo->data))
			return (NULL);
		pthread_mutex_lock(&philo->is_eating_lock);
		if (!philo->has_reported_full && philo->data->repeat_t != 0
			&& philo->meals_ate >= philo->data->repeat_t)
		{
			pthread_mutex_lock(&philo->data->done_eating_count_lock);
			philo->data->all_have_eaten++;
			pthread_mutex_unlock(&philo->data->done_eating_count_lock);
			philo->has_reported_full = true;
		}
		pthread_mutex_unlock(&philo->is_eating_lock);
	}
	return (NULL);
}

int	main(int ac, char **av)
{
	t_philo	*philos;
	t_data	data;

	if ((ac != 5 && ac != 6) || (is_input_valid(ac, av)))
	{
		write(2, "Error! invalid input", 20);
		return (1);
	}
	if (init_data(&data, av, ac) != 0)
		return (1);
	if (init_philo(&philos, &data) != 0)
	{
		free(data.forks);
		return (1);
	}
	create_join_threads(&data, philos);
	clean_up_data(&data);
	free(philos);
	return (0);
}
