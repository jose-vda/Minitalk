/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-vda <jose-vda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 19:21:49 by jose-vda          #+#    #+#             */
/*   Updated: 2025/07/24 15:31:52 by jose-vda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minitalk.h"

static void	ft_freexit(t_data *data, int select)
{
	if (select == 1)
	{
		free(data->str);
		data->str = NULL;
		data->index = 0;
		data->c = 0;
		data->len = 0;
		data->i = 0;
	}
	else if (select == 2)
	{
		data->len = 0;
		data->i = 0;
	}
}

static void	ft_handle_char(int sig, t_data *data)
{
	data->c = (data->c << 1) + (sig == SIGUSR1);
	data->i++;
	if (data->i == 8)
	{
		data->str[data->index++] = data->c;
		if (data->index == (data->len - 1))
		{
			data->str[data->index] = '\0';
			write(1, data->str, data->len);
			ft_freexit(data, 1);
		}
		data->i = 0;
	}
}

static void	ft_handle_len(int sig, t_data *data)
{
	data->len = (data->len << 1) + (sig == SIGUSR1);
	data->i++;
	if (data->i == 32)
	{
		data->str = malloc(data->len + 1);
		if (!data->str)
			ft_freexit(data, 2);
		data->i = 0;
	}
}

static void	ft_handle(int sig, siginfo_t *info, void *context)
{
	static t_data	data;

	(void)context;
	if (data.str)
	{
		ft_handle_char(sig, &data);
		write(1, "\0", 1);
	}
	else
		ft_handle_len(sig, &data);
	if (info && info->si_pid)
		kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	ft_putstr_nbr("PID: ", getpid());
	sa.sa_sigaction = ft_handle;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
}
