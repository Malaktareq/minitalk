/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: malsharq <malsharq@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/06 19:04:46 by malsharq          #+#    #+#             */
/*   Updated: 2025/01/11 19:27:39 by malsharq         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

char	*g_buf;

void	clear_data_and_wait(t_data *data)
{
	data->ch = 0;
	data->bits = 0;
	data->count = 0;
	free(g_buf);
	g_buf = NULL;
}

void	handler1(int num)
{
	static t_data	data;
	int				i;

	i = 0;
	if (num == SIGUSR1)
	{
		data.ch = (data.ch << 1);
	}
	else if (num == SIGUSR2)
		data.ch = (data.ch << 1) | 1;
	data.bits++;
	if (data.bits == 8)
	{
		while (g_buf[i] != -1)
			i++;
		g_buf[i] = data.ch;
		if (data.ch == '\0')
		{
			ft_printf("%s\n", g_buf);
			clear_data_and_wait(&data);
		}
	}
	if (data.bits == 8)
		data.bits = 0;
}

char	*ft_realloc(char *str, int size)
{
	char	*str1;

	str1 = malloc(size);
	if (!str1)
		return (NULL);
	ft_memcpy(str1, str, size - 1);
	str1[size - 1] = -1;
	free(str);
	return (str1);
}

void	fun(void)
{
	int	char_count;

	char_count = 1;
	while (1)
	{
		pause();
		if (g_buf == NULL)
		{
			char_count = 1;
			g_buf = malloc(char_count);
			if (!g_buf)
				exit(EXIT_FAILURE);
			ft_memset(g_buf, -1, 1);
		}
		if (g_buf[char_count - 1] != '\0' && g_buf[char_count - 1] != -1)
		{
			char_count++;
			g_buf = ft_realloc(g_buf, char_count);
			if (!g_buf)
				exit(EXIT_FAILURE);
		}
	}
}

int	main(void)
{
	g_buf = NULL;
	ft_printf("%i\n", getpid());
	signal(SIGUSR1, handler1);
	signal(SIGUSR2, handler1);
	fun();
	return (0);
}
