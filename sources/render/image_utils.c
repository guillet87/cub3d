/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:39:17 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 15:36:01 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_map_player(int x, int y, t_data *data)
{
	float	pos_x;
	float	pos_y;

	pos_x = data->player.pos_x;
	pos_y = data->player.pos_y;
	if (x * 3 >= pos_x * data->win_width / data->map_width[0] - 10
		&& x * 3 <= (pos_x * (data->win_width / data->map_width[0]) + 10)
		&& y * 3 >= (pos_y * (data->win_height / data->map_height) - 10)
		&& y * 3 <= pos_y * (data->win_height / data->map_height) + 10)
		return (1);
	return (0);
}

static size_t	ft_max_width(int *tab, t_data *data)
{
	size_t	max;
	int		i;

	i = 0;
	max = 0;
	while (i < data->map_height)
	{
		if (max < (size_t) tab[i])
			max = (size_t) tab[i];
		i++;
	}
	return (max);
}

int	is_map_wall(int x, int y, t_data *data)
{
	int	co_w;
	int	co_h;
	int	map_x;
	int	map_y;

	if (data->max_width == 0)
		data->max_width = ft_max_width(data->map_width, data);
	co_w = data->win_width / data->max_width;
	co_h = data->win_height / data->map_height;
	map_x = x * 3 / co_w;
	map_y = y * 3 / co_h;
	if (map_y < (int) data->map_height && map_x < (int) data->max_width + 1)
	{
		if (map_x >= data->map_width[map_y] || data->map[map_y][map_x] == '1'
			|| data->map[map_y][map_x] == ' ')
			return (1);
	}
	return (0);
}

void	set_image_pixel(t_img *image, int x, int y, int color)
{
	int	pixel;

	pixel = y * (image->size_line / 4) + x;
	image->addr[pixel] = color;
}
