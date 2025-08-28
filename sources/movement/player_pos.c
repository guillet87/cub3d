/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_pos.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:37:12 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 14:26:57 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	is_valid_pos_wall_collision(t_data *data, double x, double y)
{
	if (data->map[(int)y][(int)x] == '0')
		return (true);
	return (false);
}

static bool	is_valid_pos_in_map(t_data *data, double x, double y)
{
	if ((x - 0.25) < 0.0 || data->map[(int)y][(int)(x - 0.25)] == ' '
		|| (x + 0.25) > (double)data->map_width[(int)y]
		|| data->map[(int)y][(int)(x + 0.25)] == ' ' )
		return (false);
	else if ((y - 0.25) < 0.0 || data->map[(int)(y - 0.25)][(int)x] == ' '
		|| (y + 0.25) > (double)data->map_height
		|| data->map[(int)(y + 0.25)][(int)x] == ' '
		|| x > (double)data->map_width[(int)(y + 0.25)])
		return (false);
	return (true);
}

static bool	is_valid_pos(t_data *data, double x, double y)
{
	if (!BONUS && is_valid_pos_in_map(data, x, y))
		return (true);
	else if (BONUS && is_valid_pos_wall_collision(data, x, y))
		return (true);
	return (false);
}

int	validate_move(t_data *data, double new_x, double new_y)
{
	int	moved;

	moved = 0;
	if (is_valid_pos(data, new_x, data->player.pos_y))
	{
		data->player.pos_x = new_x;
		moved = 1;
	}
	if (is_valid_pos(data, data->player.pos_x, new_y))
	{
		data->player.pos_y = new_y;
		moved = 1;
	}
	return (moved);
}
