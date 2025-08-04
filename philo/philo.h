/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zhassna <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 07:57:03 by zhassna           #+#    #+#             */
/*   Updated: 2025/05/24 03:23:48 by zhassna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_data
{
	int				num_of_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				repeat_t;
	bool			is_dead;
	int				all_have_eaten;
	long long		start;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	death_lock;
	pthread_mutex_t	done_eating_count_lock;
	struct s_philo	*philos;
}					t_data;

typedef struct s_philo
{
	int				id;
	int				right_fork;
	int				left_fork;
	int				meals_ate;
	bool			has_reported_full;
	t_data			*data;
	pthread_t		thread;
	pthread_mutex_t	is_eating_lock;
	long long		ate_stamp;
	long long		last_meal;
}					t_philo;

void				*routine(void *arg);
int					is_input_valid(int ac, char **av);
int					my_atoi(char *av);
long long			get_time(void);
void				ft_sleep(t_data *data, long time);
void				*monitoring_ma(void *arg);
void				create_join_threads(t_data *data, t_philo *philo);
void				one_philo(t_philo *philo, t_data *data);
void				clean_up_data(t_data *data);
int					check_for_death(t_data *data);
void				ft_message(t_philo *philo, char *str, bool flag);
void				wait_your_turn(t_philo *philo);
int					init_philo(t_philo **philos, t_data *data);
int					init_data(t_data *data, char **av, int ac);

#endif
