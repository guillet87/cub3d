/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_file_data.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:34:29 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 12:55:28 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	*get_texture_path(char *line)
{
	int		len;
	int		i;
	char	*path;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	len = i;
	while (line[len] && line[len] != ' ' && line[len] != '\t')
		len++;
	path = malloc(sizeof(char) * (len - i + 1));
	if (!path)
		return (NULL);
	len = 0;
	while (line[i] && (line[i] != ' ' && line[i] != '\t' && line[i] != '\n'))
		path[len++] = line[i++];
	path[len] = '\0';
	while (line[i] && (line[i] == ' ' || line[i] == '\t'))
		i++;
	if (line[i] && line[i] != '\n')
	{
		free(path);
		path = NULL;
	}
	return (path);
}

static int	fill_direction_textures(t_texinfo *textures, char *line)
{
	if (line[2] && ft_isprint(line[2]))
		return (ERR);
	if (line[0] == 'N' && line[1] == 'O' && !(textures->north))
		textures->north = get_texture_path(&line[2]);
	else if (line[0] == 'S' && line[1] == 'O' && !(textures->south))
		textures->south = get_texture_path(&line[2]);
	else if (line[0] == 'W' && line[1] == 'E' && !(textures->west))
		textures->west = get_texture_path(&line[2]);
	else if (line[0] == 'E' && line[1] == 'A' && !(textures->east))
		textures->east = get_texture_path(&line[2]);
	else
		return (ERR);
	return (SUCCESS);
}

static int	ignore_whitespaces_get_info(t_data *data, char *line)
{
	int	i;

	i = 0;
	while (is_a_white_space(line[i]))
		i++;
	if (ft_isprint(line[i]) && !ft_isdigit(line[i]))
	{
		if (line[i + 1] && ft_isprint(line[i + 1]))
		{
			if (fill_direction_textures(&data->texinfo, &line[i]) == ERR)
				return (err_msg(data->path, ERR_TEX_INVALID, FAILURE));
		}
		else
		{
			if (fill_color_textures(&data->texinfo, &line[i]) == ERR)
				return (err_msg(data->path, ERR_FLOOR_CEILING, FAILURE));
		}
	}
	else if (ft_isdigit(line[i]))
	{
		if (parse_map(data, line) == ERR)
			return (err_msg(data->path, ERR_INVALID_MAP, ERR));
		return (SUCCESS);
	}
	return (CONTINUE);
}

int	get_file_data(t_data *data)
{
	int		ret;
	char	*line;

	open(data->path, O_RDONLY);
	line = get_next_line(data->fd);
	while (line)
	{
		ret = ignore_whitespaces_get_info(data, line);
		if (ret == FAILURE)
			return (close_fd_and_return(data, line, FAILURE));
		else if (ret == SUCCESS)
			return (SUCCESS);
		else if (ret == ERR)
			return (FAILURE);
		free(line);
		line = get_next_line(data->fd);
	}
	close(data->fd);
	return (SUCCESS);
}
