/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: made-jes <made-jes@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 19:06:13 by made-jes          #+#    #+#             */
/*   Updated: 2026/01/25 20:35:16 by made-jes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_data			data;
	t_philo			philos[250];
	pthread_mutex_t	forks[250];

	if (check_args(ac, av, &data))
		return (ft_error("Invalid arguments.\n"));
	if (init_all(&data, philos, forks))
		return (ft_error("Init failed.\n"));
	join_threads(philos, &data);
	clean_mutexes(&data, forks);
	printf("End of simulation\n");
	return (0);
}
