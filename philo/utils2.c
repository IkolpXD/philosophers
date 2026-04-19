/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: made-jes <made-jes@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 22:03:22 by made-jes          #+#    #+#             */
/*   Updated: 2026/01/25 20:34:08 by made-jes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_usleep(int duration, t_philo *philo)
{
	long long	start;
	long long	now;

	start = get_time_ms();
	while (1)
	{
		pthread_mutex_lock(&philo->data->flag_mutex);
		if (philo->data->flag_dead)
		{
			pthread_mutex_unlock(&philo->data->flag_mutex);
			return ;
		}
		pthread_mutex_unlock(&philo->data->flag_mutex);
		philo_dead(philo);
		now = get_time_ms();
		if (now - start >= duration)
			break ;
		usleep(500);
	}
}

static int	set_flag_death(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->flag_mutex);
	if (!philo->data->flag_dead)
	{
		philo->data->flag_dead = 1;
		pthread_mutex_unlock(&philo->data->flag_mutex);
		print_action(philo, "died");
		return (1);
	}
	pthread_mutex_unlock(&philo->data->flag_mutex);
	return (1);
}

int	philo_dead(t_philo *philo)
{
	long long	now;
	int			already_dead;

	pthread_mutex_lock(&philo->data->flag_mutex);
	already_dead = philo->data->flag_dead;
	pthread_mutex_unlock(&philo->data->flag_mutex);
	if (already_dead)
		return (1);
	pthread_mutex_lock(&philo->data->meal_mutex);
	now = get_time_ms();
	if (now - philo->last_meal >= philo->data->time_to_die)
	{
		pthread_mutex_unlock(&philo->data->meal_mutex);
		return (set_flag_death(philo));
	}
	pthread_mutex_unlock(&philo->data->meal_mutex);
	return (0);
}

long long	get_time_ms(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return ((long long)now.tv_sec * 1000LL + (long long)now.tv_usec / 1000LL);
}
