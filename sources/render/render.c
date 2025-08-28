/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:40:37 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 13:57:39 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_frame_image_pixel(t_data *data, t_img *image, int x, int y)
{
	if (x < data->win_width / 3 && y < data->win_height / 3 && BONUS)
	{
		if (is_map_player(x, y, data))
			set_image_pixel(image, x, y, data->texinfo.hex_ceiling + 1000);
		else if (is_map_wall(x, y, data))
			set_image_pixel(image, x, y, data->texinfo.hex_ceiling + 100000);
		else
			set_image_pixel(image, x, y, data->texinfo.hex_ceiling + 10000000);
	}
	else
	{
		if (data->texture_pixels[y][x] > 0)
			set_image_pixel(image, x, y, data->texture_pixels[y][x]);
		else if (y < data->win_height / 2)
			set_image_pixel(image, x, y, data->texinfo.hex_ceiling);
		else if (y < data->win_height -1)
			set_image_pixel(image, x, y, data->texinfo.hex_floor);
	}
}

static void	render_frame(t_data *data)
{
	t_img	image;
	int		x;
	int		y;

	image.img = NULL;
	init_img(data, &image, data->win_width, data->win_height);
	y = 0;
	while (y < data->win_height)
	{
		x = 0;
		while (x < data->win_width)
		{
			set_frame_image_pixel(data, &image, x, y);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(data->mlx, data->win, image.img, 0, 0);
	mlx_destroy_image(data->mlx, image.img);
}

void	render_images(t_data *data)
{
	init_texture_pixels(data);
	raycasting(&data->player, data, 0, data->ray);
	render_frame(data);
}

int	render(t_data *data)
{
	if (BONUS)
		ft_mouse_hook(data);
	data->player.has_moved += move_player(data);
	if (data->player.has_moved == 0)
		return (0);
	render_images(data);
	return (0);
}
