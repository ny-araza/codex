/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ny-araza <ny-araza@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 13:08:57 by ny-araza          #+#    #+#             */
/*   Updated: 2026/12/14 13:32:38 by ny-araza         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <pthread.h>
# include <stddef.h>
# include <stdlib.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>
# include <stdio.h>
# include <string.h>

typedef struct s_config
{
	int		number_of_coders;
	long	time_to_burnout;
	long	time_to_compile;
	long	time_to_debug;
	long	time_to_refactor;
	int		number_of_compiles_required;
	long	dongle_cooldown;
	int		scheduler;
}	t_config;

typedef struct s_dongle
{
	int				id;
	int				available;
	long long		available_at;
	pthread_mutex_t	dongle_mutex;
}	t_dongle;

typedef struct s_coder
{
	int			id;
	int			compile_count;
	int			is_compiling;
	int			is_burned_out;
	long long	last_compile_start;
	long long	deadline;
	long long	request_time;
	t_dongle	*left_dongle;
	t_dongle	*right_dongle;
	pthread_t	thread;
}	t_coder;

typedef struct s_heap
{
	t_coder	**coders;
	int		size;
	int		capacity;
	int		scheduler;
}	t_heap;

typedef struct s_simulation
{
	t_config		config;
	t_coder			*coders;
	t_dongle		*dongles;
	t_heap			heap;

	int				simulation_running;
	int				finished_coders;

	long long		start_time;

	pthread_mutex_t	resource_mutex;
	pthread_cond_t	resource_cond;

	pthread_mutex_t	state_mutex;
	pthread_cond_t	state_cond;

	pthread_mutex_t	print_mutex;
	pthread_t		monitor_thread;
	int				monitor_created;
	int				created_coders;
}	t_simulation;

typedef struct s_thread_data
{
	t_coder			*coder;
	t_simulation	*simulation;
}	t_thread_data;

int			ft_heap_init(t_heap *heap, int capacity, int scheduler);
int			ft_heap_push(t_heap *heap, t_coder *coder);
t_coder		*ft_heap_pop(t_heap *heap);
t_coder		*ft_heap_peek(t_heap *heap);
void		ft_heap_destroy(t_heap *heap);
int			ft_parse(int argc, char **argv, t_config *config);
int			ft_init_coders(t_simulation *sim);
int			ft_init_dongles(t_simulation *sim);
int			ft_init_sync(t_simulation *sim);
void		ft_link_dongles(t_simulation *sim);
long long	ft_get_time_ms(void);
void		*ft_coder_routine(void *args);
void		ft_wait_cooldown(t_simulation *sim, long long available_at);
void		ft_release_dongles(t_coder *coder, t_simulation *sim);
int			ft_request_dongles(t_coder *coder, t_simulation *sim);
int			ft_can_take_dongles(t_coder *coder, long long now);
void		*ft_monitor(void *arg);
void		ft_set_timeout(struct timespec *timeout, long long remaining);
void		ft_handle_burnout(t_simulation *simulation, int burned_index,
				long long now);
int			ft_monitor_check(t_simulation *simulation, long long *now,
				struct timespec *timeout);
void		ft_stop_simulation(t_simulation *simulation);
int			ft_join_threads(t_simulation *simulation);
void		ft_cleanup(t_simulation *simulation);
int			ft_create_thread_utils(int *status,
				int *join_status, t_simulation *sim, t_thread_data *tdata);
int			ft_start_threads(t_simulation *sim, t_thread_data *tdata);
int			ft_is_running(t_simulation *sim);
void		ft_mark_finished(t_simulation *sim);
void		ft_heapify_down(t_heap *heap, int i);
void		ft_heapify_up(t_heap *heap, int i);
void		ft_set_timeout(struct timespec *timeout, long long remaining);
void		ft_monitor_up_thread(t_simulation *sim);
void		ft_print_action(t_coder *coder, t_simulation *sim, char *action);
int			ft_has_higher_priority(t_heap *heap, t_coder *a, t_coder *b);
int			ft_heap_remove(t_heap *heap, t_coder *coder);
int			ft_taken_dongle(t_coder *coder, t_simulation *sim);
int			ft_taken_dongle_priority(t_simulation *sim, t_coder *coder);
long long	ft_cooldown_end(t_coder *c, long long now);
int			ft_is_my_turn(t_coder *coder, long long now, t_simulation *sim);
int			ft_share_dongle(t_coder *a, t_coder *b);
int			ft_is_digit(char c);
int			ft_atoi(const char *nptr);
void		ft_smart_sleep(t_simulation *sim, long long duration_ms);

#endif
