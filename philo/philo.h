/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: made-jes <made-jes@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 19:06:22 by made-jes          #+#    #+#             */
/*   Updated: 2026/01/25 20:34:21 by made-jes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h> 

typedef struct s_data
{
	int				philo_num;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				max_meals;
	int				flag_dead;
	long long		start_time;
	int				finished_count;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	flag_mutex;
	pthread_mutex_t	finished_mutex;
}				t_data;

typedef struct s_philo
{
	pthread_t	thread;
	int			id;
	int			eat_count;
	int			left_fork_id;
	int			right_fork_id;
	long long	last_meal;
	t_data		*data;
}				t_philo;

int			ft_atoi_is_number(const char *str);
int			check_args(int ac, char **av, t_data *data);
int			ft_error(const char *msg);
int			init_all(t_data *data, t_philo *philos, pthread_mutex_t *forks);
long long	get_time_ms(void);
int			join_threads(t_philo *philos, t_data *data);
void		print_action(t_philo *philo, char *msg);
void		ft_usleep(int duration, t_philo *philo);
void		*philo_routine(void *arg);
void		clean_mutexes(t_data *data, pthread_mutex_t *forks);
int			philo_dead(t_philo *philo);
void		solo_routine(t_philo *philo);
void		think_time(t_philo *philo);
int			all_finished(t_philo *philo);

#endif
