/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_borders.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:32:39 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 14:27:18 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	get_map_width_height(t_data *data)
{
	int	i;

	i = 0;
	while (data->map[i])
		i++;
	data->map_height = i;
	i = 0;
	data->map_width = malloc (sizeof(int) * data->map_height);
	while (data->map[i])
	{
		data->map_width[i] = ft_strlen(data->map[i]);
		i++;
	}
}

int	check_map_sides(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	get_map_width_height(data);
	while (data->map[i])
	{
		j = 0;
		while (data->map[i][j])
		{
			if (data->map[i][j] != ' ' && data->map[i][j] != '1')
			{
				if (i == 0 || j == 0 || j == data->map_width[i] - 1
					|| i == data->map_height - 1 || data->map[i][j + 1] == ' '
					|| data->map[i][j - 1] == ' ' || data->map[i + 1][j] == ' '
					|| data->map[i - 1][j] == ' ')
					return (FAILURE);
			}
			j++;
		}
		i++;
	}
	return (SUCCESS);
}
