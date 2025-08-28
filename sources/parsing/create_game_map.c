/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_game_map.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:33:40 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 12:54:53 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*duplicate_line(char *row)
{
	int		i;
	char	*new;

	i = 0;
	while (row[i] && row[i] != '\n')
		i++;
	if (i == 0)
		return (NULL);
	new = ft_calloc(i + 1, sizeof(char));
	if (!new)
		return (NULL);
	i = 0;
	while (row[i] && row[i] != '\n')
	{
		new[i] = row[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

static char	**add_new_line_to_tab(char **map, int len)
{
	char	**tmp;
	int		height;
	int		i;

	height = 0;
	while (map && map[height])
		height++;
	tmp = ft_calloc(height + 2, sizeof(char *));
	if (!tmp)
		return (NULL);
	i = 0;
	while (map && map[i])
	{
		tmp[i] = duplicate_line(map[i]);
		i++;
	}
	tmp[i] = ft_calloc(len + 1, sizeof(char));
	if (!tmp[i])
		return (NULL);
	tmp[i + 1] = NULL;
	if (map != NULL)
		free_tab((void **)map);
	return (tmp);
}

static int	valid_map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '1')
			return (1);
		i++;
	}
	return (0);
}

static int	nothing_after_map(t_data *data)
{
	char	*line;
	int		i;

	line = get_next_line(data->fd);
	while (line)
	{
		i = 0;
		while (line[i])
		{
			if (!is_a_white_space(line[i]))
			{
				free(line);
				return (0);
			}
			i++;
		}
		free(line);
		line = get_next_line(data->fd);
	}
	return (1);
}

int	parse_map(t_data *data, char *line)
{
	int	i;
	int	j;

	i = 0;
	while (line)
	{
		if (valid_map_line(line))
		{
			data->map = add_new_line_to_tab(data->map, ft_strlen(line));
			j = -1;
			while (line[++j] && line[j] != '\n')
				data->map[i][j] = line[j];
			data->map[i++][j] = '\0';
			free(line);
			line = get_next_line(data->fd);
		}
		else
		{
			if (nothing_after_map(data))
				return (close_fd_and_return(data, line, SUCCESS));
			else
				return (close_fd_and_return(data, line, ERR));
		}
	}
	return (SUCCESS);
}
