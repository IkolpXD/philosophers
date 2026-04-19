/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: made-jes <made-jes@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/11 15:53:41 by made-jes          #+#    #+#             */
/*   Updated: 2026/01/11 15:53:41 by made-jes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	all_finished(t_philo *philo)
{
	int	finished;

	if (philo->data->max_meals == -1)
		return (0);
	pthread_mutex_lock(&philo->data->finished_mutex);
	finished = (philo->data->finished_count >= philo->data->philo_num);
	pthread_mutex_unlock(&philo->data->finished_mutex);
	return (finished);
}

void	think_time(t_philo *philo)
{
	long long	time_think;

	if (philo->data->philo_num % 2 == 0)
	{
		time_think = philo->data->time_to_eat - philo->data->time_to_sleep;
		if (time_think < 0)
			time_think = 0;
	}
	else
	{
		time_think = (philo->data->time_to_eat * 2)
			- philo->data->time_to_sleep;
		if (time_think < 0)
			time_think = 0;
	}
	if (time_think > 0)
		ft_usleep(time_think, philo);
}

void	solo_routine(t_philo *philo)
{
	philo->last_meal = get_time_ms();
	pthread_mutex_lock(&philo->data->forks[philo->left_fork_id]);
	print_action(philo, "has taken a fork");
	ft_usleep(philo->data->time_to_die, philo);
	pthread_mutex_unlock(&philo->data->forks[philo->left_fork_id]);
	philo_dead(philo);
}
