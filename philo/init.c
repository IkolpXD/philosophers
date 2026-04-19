/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: made-jes <made-jes@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 19:32:38 by made-jes          #+#    #+#             */
/*   Updated: 2026/01/21 23:43:37 by made-jes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_args(int ac, char **av, t_data *data)
{
	if (ac != 5 && ac != 6)
		return (1);
	data->philo_num = ft_atoi_is_number(av[1]);
	data->time_to_die = ft_atoi_is_number(av[2]);
	data->time_to_eat = ft_atoi_is_number(av[3]);
	data->time_to_sleep = ft_atoi_is_number(av[4]);
	if (ac == 6)
		data->max_meals = ft_atoi_is_number(av[5]);
	else
		data->max_meals = -1;
	data->flag_dead = 0;
	if (!data->philo_num || !data->time_to_die || !data->time_to_eat
		|| !data->time_to_sleep || (ac == 6 && !data->max_meals))
		return (1);
	if (data->philo_num > 250)
		return (1);
	return (0);
}

static int	init_philo(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->philo_num)
	{
		philos[i].id = i + 1;
		philos[i].eat_count = 0;
		philos[i].left_fork_id = i;
		philos[i].right_fork_id = (i + 1) % data->philo_num;
		philos[i].last_meal = data->start_time;
		philos[i].data = data;
		i++;
	}
	return (0);
}

int	init_all(t_data *data, t_philo *philos, pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	data->forks = forks;
	data->start_time = get_time_ms();
	init_philo(data, philos);
	pthread_mutex_init(&data->meal_mutex, NULL);
	pthread_mutex_init(&data->print_mutex, NULL);
	pthread_mutex_init(&data->flag_mutex, NULL);
	pthread_mutex_init(&data->finished_mutex, NULL);
	data->finished_count = 0;
	while (i < data->philo_num)
	{
		pthread_mutex_init(&forks[i], NULL);
		i++;
	}
	i = 0;
	while (i < data->philo_num)
	{
		if (pthread_create(&philos[i].thread, NULL, &philo_routine,
				&philos[i]) != 0)
			return (1);
		i++;
	}
	return (0);
}

int	join_threads(t_philo *philos, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->philo_num)
		pthread_join(philos[i++].thread, NULL);
	return (0);
}

void	clean_mutexes(t_data *data, pthread_mutex_t *forks)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&data->meal_mutex);
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->flag_mutex);
	while (i < data->philo_num)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
}
