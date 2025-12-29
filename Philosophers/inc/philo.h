/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gbode <gbode@student.42berlin.de>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:10:29 by gbode             #+#    #+#             */
/*   Updated: 2025/10/28 15:10:31 by gbode            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <sys/time.h>
# include <unistd.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>

typedef struct s_data	t_data;
typedef struct s_philo	t_philo;

typedef struct s_data
{
	int				number_of_philosophers;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				number_of_times_each_must_eat;
	pthread_mutex_t	*forks;
	int				end_simulation;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	waiter;
	t_philo			*philosophers;
	pthread_t		monitor_thread;
	long long		simulation_start_time;
}	t_data;

typedef struct s_philo
{
	int				id;
	long long		last_meal_time;
	int				eat_count;
	int				left_fork_id;
	int				right_fork_id;
	int				has_left_fork;
	int				has_right_fork;
	pthread_mutex_t	philo_mutex;
	t_data			*shared_rules;
	pthread_t		thread;
}	t_philo;

typedef struct s_order
{
	int				first;
	int				second;
}	t_order;

//parsing
int			parse_and_validate_main(int argc, char **argv, t_data *init_data);
int			check_format(int argc, char **argv);
int			init_philos(int argc, char **argv, t_data *init_data);

//sim_init
int			init_simulation(t_data *data);
int			init_forks(t_data *data);
int			init_philosophers(t_data *data);

//threads
void		*philosopher_routine(void *arg);
void		routine_loop(t_philo *philo, int first_iteration);
int			start_simulation(t_data *data);
void		*monitor_routine(void *arg);
int			check_death(t_data *data);

//threads_helpers
int			check_stop(t_philo *philo);
long long	get_current_time_ms(void);
int			handle_death(t_data *data, int philo_id, long long timestamp);

//philo_action
void		think(t_philo *philo);
void		eat(t_philo *philo);
void		return_forks(t_philo *philo);
void		sleep_philo(t_philo *philo);
int			all_ate_enough(t_data *data);

//philo_action_take_forks
void		take_forks(t_philo *philo);
int			lock_two_forks(t_philo *philo);
t_order		order_forks(int left, int right);
void		print_fork_taken(t_philo *philo);

//philo_print
void		safe_print(t_philo *philo, const char *msg);

//better_sleep
void		better_sleep_ms(t_philo *philo, long long ms);

//errors
int			error_message(char	*msg);

//cleanup
void		cleanup(t_data *data, t_philo *philos, 
				int forks_init, int philos_init);

//libft
size_t		ft_strlen(const char *s);
int			ft_isdigit(int i);
int			ft_atoi(const char *nptr);

#endif