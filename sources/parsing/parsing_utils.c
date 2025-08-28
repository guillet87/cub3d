/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:35:08 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 12:52:36 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_a_white_space(char c)
{
	if (c == ' ' || c == '\t' || c == '\r'
		|| c == '\n' || c == '\v' || c == '\f')
		return (1);
	else
		return (0);
}

bool	is_dir(char *arg)
{
	int		fd;
	bool	ret;

	ret = false;
	fd = open(arg, O_DIRECTORY);
	if (fd >= 0)
	{
		close (fd);
		ret = true;
	}
	return (ret);
}

int	check_file(int ac, char *av, int cub0_xpm1)
{
	if (ac != 2)
		return (FAILURE);
	if (is_dir(av))
		return (FAILURE);
	if (cub0_xpm1 == 0)
	{
		if (ft_strncmp(&av[(ft_strlen((const char *)av) - 4)], ".cub", 4))
			return (FAILURE);
	}
	else if (cub0_xpm1 == 1)
	{
		if (ft_strncmp(&av[(ft_strlen((const char *)av) - 4)], ".xpm", 4))
			return (FAILURE);
	}
	return (SUCCESS);
}

int	close_fd_and_return(t_data *data, char *line, int to_return)
{
	if (line)
		free(line);
	line = NULL;
	close(data->fd);
	return (to_return);
}
