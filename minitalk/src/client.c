/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-vda <jose-vda@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 19:21:30 by jose-vda          #+#    #+#             */
/*   Updated: 2025/07/24 16:00:55 by jose-vda         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minitalk.h"

int			g_receive_sig = 0;

void	receive(int sig)
{
	(void)sig;
	g_receive_sig = 1;
}

static int	is_valid(const char *s)
{
	int	i;
	int	pid;

	i = 0;
	if (!s || !s[0])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	pid = ft_atoi(s);
	if (pid < 1)
		return (0);
	return (1);
}

static void	send_len(int len, int pid)
{
	int	i;

	i = 31;
	while (i >= 0)
	{
		g_receive_sig = 0;
		if ((len >> i) & 1)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		while (!g_receive_sig)
			pause();
		i--;
	}
}

static void	send_message(int pid, char *message)
{
	int	i;
	int	letter;

	letter = 0;
	while (message[letter])
	{
		i = 7;
		while (i >= 0)
		{
			g_receive_sig = 0;
			if ((message[letter] >> i) & 1)
				kill(pid, SIGUSR1);
			else
				kill(pid, SIGUSR2);
			while (!g_receive_sig)
				pause();
			i--;
		}
		letter++;
	}
}

int	main(int ac, char **av)
{
	struct sigaction	sa;
	int					sv_pid;

	if (ac != 3 || !is_valid(av[1]))
		exit(write(2, "Error!\n", 7));
	sv_pid = ft_atoi(av[1]);
	sa.sa_handler = receive;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	send_len(ft_strlen(av[2]) + 1, sv_pid);
	send_message(sv_pid, av[2]);
	return (0);
}
