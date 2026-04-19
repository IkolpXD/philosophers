/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: made-jes <made-jes@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 16:15:39 by made-jes          #+#    #+#             */
/*   Updated: 2026/01/11 16:04:31 by made-jes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	take_one_fork(t_philo *philo, int fork_id, int other_fork_id)
{
	pthread_mutex_lock(&philo->data->forks[fork_id]);
	if (philo_dead(philo))
	{
		pthread_mutex_unlock(&philo->data->forks[fork_id]);
		if (other_fork_id != -1)
			pthread_mutex_unlock(&philo->data->forks[other_fork_id]);
		return (1);
	}
	print_action(philo, "has taken a fork");
	return (0);
}

static int	take_forks(t_philo *philo)
{
	int	first;
	int	second;

	if (philo->id % 2 == 0)
	{
		first = philo->right_fork_id;
		second = philo->left_fork_id;
	}
	else
	{
		first = philo->left_fork_id;
		second = philo->right_fork_id;
	}
	if (take_one_fork(philo, first, -1))
		return (1);
	if (take_one_fork(philo, second, first))
		return (1);
	return (0);
}

static int	check_meal_limit(t_philo *philo)
{
	if (philo->data->max_meals != -1
		&& philo->eat_count >= philo->data->max_meals)
	{
		pthread_mutex_lock(&philo->data->finished_mutex);
		philo->data->finished_count++;
		pthread_mutex_unlock(&philo->data->finished_mutex);
		return (1);
	}
	return (0);
}

static	int	philo_eat(t_philo *philo)
{
	if (philo_dead(philo))
		return (1);
	if (take_forks(philo))
		return (1);
	print_action(philo, "is eating");
	pthread_mutex_lock(&philo->data->meal_mutex);
	philo->last_meal = get_time_ms();
	philo->eat_count++;
	pthread_mutex_unlock(&philo->data->meal_mutex);
	ft_usleep(philo->data->time_to_eat, philo);
	pthread_mutex_unlock(&philo->data->forks[philo->left_fork_id]);
	pthread_mutex_unlock(&philo->data->forks[philo->right_fork_id]);
	if (check_meal_limit(philo))
		return (1);
	return (0);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->philo_num == 1)
		return ((solo_routine(philo), NULL));
	if (philo->id % 2 == 0)
		ft_usleep(philo->data->time_to_eat / 2, philo);
	while (1)
	{
		if (philo_dead(philo) || all_finished(philo))
			break ;
		if (philo_eat(philo))
			break ;
		if (all_finished(philo))
			break ;
		print_action(philo, "is sleeping");
		ft_usleep(philo->data->time_to_sleep, philo);
		if (philo_dead(philo) || all_finished(philo))
			break ;
		print_action(philo, "is thinking");
		think_time(philo);
	}
	return (NULL);
}
