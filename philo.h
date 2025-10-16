/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcools <gcools@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/12 23:08:24 by guillaumeco       #+#    #+#             */
/*   Updated: 2024/09/09 13:57:59 by gcools           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// --Includes--
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <pthread.h>
#include <sys/time.h>
#include <limits.h>
#include <errno.h>

#define RST	"\033[0m"		//	Reset the color
#define RED	"\033[1;31m"	//	Bold RED
#define G	"\033[1;32m"	//	Bold GREEN
#define Y	"\033[1;33m"	//	Bold YELLOW
#define B	"\033[1;34m"	//	Bold BLUE
#define M	"\033[1;35m"	//	Bold MAGENTA
#define C	"\033[1;36m"	//	Bold CYAN
#define W	"\033[1;37m"	//	Bold WHITE

#define DEBUG_MODE	0

typedef enum e_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FIRST_FORK,
	TAKE_SECOND_FORK,
	DIED,
}	t_philo_status;

typedef enum e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
}	t_opcode;

typedef enum e_time_code
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}	t_time_code;

// --Structures--

typedef pthread_mutex_t	t_mutex;
typedef struct s_table	t_table;

typedef struct s_fork
{
	t_mutex	fork;
	int		fork_id;
}	t_fork;

typedef struct s_philo
{
	int			id;
	long		meals_counter;
	bool		full;
	long		last_meal_time;
	t_fork		*first_fork;
	t_fork		*second_fork;
	pthread_t	thread_id;
	t_mutex		philo_mutex;
	t_table		*table;
}	t_philo;

typedef struct s_table
{
	long		philo_nbr;
	long		time_to_die;
	long		time_to_eat;
	long		time_to_sleep;
	long		nbr_limit_meals;
	long		start_simulation;
	bool		end_simulation;
	bool		all_threads_ready;
	long		threads_running_nbr;
	pthread_t	monitor;
	t_mutex		table_mutex;
	t_mutex		write_mutex;
	t_fork		*forks;
	t_philo		*philos;
}	t_table;

// --UTILS--

long	gettime(t_time_code time_code);
void	error_exit(const char *error);
void	precise_usleep(long usec, t_table *table);
void	clean(t_table *table);

// --PARSING--

void	parse_input(t_table *table, char **argv);

// --INIT--

void	data_init(t_table *table);

// --SAFE FUNCTIONS--

void	*safe_malloc(size_t bytes);
void	safe_thread_handle(pthread_t *thread, void *(*foo)(void *),
			void *data, t_opcode opcode);
void	safe_mutex_handle(t_mutex *mutex, t_opcode opcode);

//	--SYNCHRO UTILS--

void	wait_all_threads(t_table *table);
bool	all_threads_running(t_mutex *mutex, long *threads, long philo_nbr);
void	increase_long(t_mutex *mutex, long *value);
void	de_synchronize_philos(t_philo *philo);

// --GETTERS AND SETTERS--

void	set_bool(t_mutex *mutex, bool *dest, bool value);
bool	get_bool(t_mutex *mutex, bool *value);
long	get_long(t_mutex *mutex, long *value);
void	set_long(t_mutex *mutex, long *dest, long value);
bool	simulation_finished(t_table *table);

// --WRITE--

void	write_status(t_philo_status status, t_philo *philo, bool debug);

// --DINNER-- 

void	dinner_start(t_table *table);
void	thinking(t_philo *philo, bool pre_simulation);

// --MONITOR--

void	*monitor_dinner(void *data);