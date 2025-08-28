/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:32:12 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 13:33:15 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_map_elements(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	data->player.dir = '0';
	while (data->map[i] != NULL)
	{
		j = 0;
		while (data->map[i][j])
		{
			while (is_a_white_space(data->map[i][j]))
				j++;
			if (data->map[i][j] && !(ft_strchr("10NSEW", data->map[i][j])))
				return (err_msg(data->path, ERR_INV_LETTER, FAILURE));
			if (data->map[i][j] && ft_strchr("NSEW", data->map[i][j])
				&& data->player.dir != '0')
				return (err_msg(data->path, ERR_NUM_PLAYER, FAILURE));
			if (ft_strchr("NSEW", data->map[i][j]) && data->player.dir == '0')
				data->player.dir = data->map[i][j];
			if (data->map[i][j])
				j++;
		}
		i++;
	}
	return (SUCCESS);
}

static int	check_position_is_valid(t_data *data)
{
	int	i;
	int	j;

	i = (int)data->player.pos_y;
	j = (int)data->player.pos_x;
	if (is_a_white_space(data->map[i][j - 1])
		|| is_a_white_space(data->map[i][j + 1])
		|| is_a_white_space(data->map[i - 1][j])
		|| is_a_white_space(data->map[i + 1][j]))
		return (FAILURE);
	return (SUCCESS);
}

static int	check_player_position(t_data *data)
{
	int	i;
	int	j;

	if (data->player.dir == '0')
		return (err_msg(data->path, ERR_PLAYER_DIR, FAILURE));
	i = 0;
	while (data->map[i])
	{
		j = 0;
		while (data->map[i][j])
		{
			if (ft_strchr("NSEW", data->map[i][j]))
			{
				data->player.pos_x = (double)j + 0.5;
				data->player.pos_y = (double)i + 0.5;
				data->map[i][j] = '0';
			}
			j++;
		}
		i++;
	}
	if (check_position_is_valid(data) == FAILURE)
		return (err_msg(data->path, ERR_PLAYER_POS, FAILURE));
	return (SUCCESS);
}

static int	check_map_height(t_data *data)
{
	int	i;

	i = 0;
	while (data->map[i])
		i++;
	return (i);
}

int	check_map_validity(t_data *data)
{
	if (!data->map)
		return (err_msg(data->path, ERR_MAP_MISSING, FAILURE));
	if (check_map_sides(data) == FAILURE)
		return (err_msg(data->path, ERR_INVALID_MAP, FAILURE));
	if (check_map_height(data) < 3)
		return (err_msg(data->path, ERR_MAP_TOO_SMALL, FAILURE));
	if (check_map_elements(data) == FAILURE)
		return (FAILURE);
	if (check_player_position(data) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}
