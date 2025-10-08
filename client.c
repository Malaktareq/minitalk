/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malsharq <malsharq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 19:02:53 by malsharq          #+#    #+#             */
/*   Updated: 2025/01/11 19:43:40 by malsharq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	send_char(unsigned char ch, int pid)
{
	int	shift;

	shift = sizeof(ch) * 8;
	while (shift--)
	{
		if (((ch >> shift) & 1) == 0)
		{
			if (kill(pid, SIGUSR1) == -1)
				exit(EXIT_FAILURE);
		}
		else
		{
			if (kill(pid, SIGUSR2) == -1)
				exit(EXIT_FAILURE);
		}
		usleep(300);
	}
}

int	main(int argc, char **argv)
{
	int		len;
	int		i;
	pid_t	pid;

	i = 0;
	if (argc == 3)
	{
		pid = ft_atoi(argv[1]);
		if (pid <= 0)
		{
			ft_putstr_fd("Invalid PID !\n", 2);
			exit(EXIT_FAILURE);
		}
		len = ft_strlen(argv[2]);
		i = 0;
		while (i < len)
		{
			send_char((unsigned char)argv[2][i], pid);
			i++;
		}
		send_char('\0', pid);
	}
	else
		ft_putstr_fd("Invalid input !\n", 2);
}
