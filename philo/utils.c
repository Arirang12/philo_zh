/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhassna <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 02:31:22 by zhassna           #+#    #+#             */
/*   Updated: 2025/07/24 02:31:25 by zhassna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_sleep(t_data *data, long time)
{
	long long	start;

	start = get_time();
	while (get_time() - start < time)
	{
		if (check_for_death(data))
			return ;
		usleep(700);
	}
}

void	ft_message(t_philo *philo, char *str, bool flag)
{
	pthread_mutex_lock(&philo->data->print_lock);
	if (check_for_death(philo->data) && flag == 0)
	{
		pthread_mutex_unlock(&philo->data->print_lock);
		return ;
	}
	printf("%lld %d %s\n", get_time() - philo->data->start, philo->id, str);
	pthread_mutex_unlock(&philo->data->print_lock);
}

int	check_for_death(t_data *data)
{
	pthread_mutex_lock(&data->death_lock);
	if (data->is_dead == true)
		return (pthread_mutex_unlock(&data->death_lock), 1);
	pthread_mutex_unlock(&data->death_lock);
	return (0);
}

int	check_starving(t_data *data, t_philo *philo)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos && !data->is_dead)
	{
		pthread_mutex_lock(&philo[i].is_eating_lock);
		if ((get_time() - philo[i].ate_stamp > data->time_to_die)
			&& (data->repeat_t == 0 || philo[i].meals_ate < data->repeat_t))
		{
			pthread_mutex_lock(&data->death_lock);
			data->is_dead = 1;
			pthread_mutex_unlock(&data->death_lock);
			pthread_mutex_unlock(&philo[i].is_eating_lock);
			ft_message(&philo[i], "died", true);
			return (1);
		}
		pthread_mutex_unlock(&philo[i].is_eating_lock);
		i++;
	}
	return (0);
}

void	*monitoring_ma(void *arg)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)arg;
	data = philo[0].data;
	while (1)
	{
		if (check_starving(data, philo))
			return (NULL);
		pthread_mutex_lock(&philo->data->done_eating_count_lock);
		if (data->repeat_t && data->all_have_eaten >= data->num_of_philos)
		{
			pthread_mutex_lock(&data->death_lock);
			data->is_dead = true;
			pthread_mutex_unlock(&data->death_lock);
			pthread_mutex_unlock(&philo->data->done_eating_count_lock);
			return (NULL);
		}
		pthread_mutex_unlock(&philo->data->done_eating_count_lock);
		usleep(100);
	}
	return (NULL);
}
