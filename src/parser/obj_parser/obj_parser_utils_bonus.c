/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_parser_utils_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 21:05:51 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/12 23:44:32 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT_bonus.h"
#include "libft.h"
#include "parser_bonus.h"

void	add_triangles_to_scene(t_scene *scene, t_array triangles)
{
	size_t	i;

	i = 0;
	while (i < triangles.len)
	{
		ft_arrayadd_back(&scene->objects, triangles.array[i], free_object);
		i++;
	}
}

void	init_object_model(t_object_model *obj, t_data *data)
{
	ft_bzero(obj, sizeof(obj));
	obj->materials = &data->scene->mtl_file_data;
	obj->triangles = ft_arraynew();
	obj->vertices = ft_arraynew();
	obj->vertex_normals = ft_arraynew();
	obj->vertex_uv = ft_arraynew();
}

void	destroy_object_model(t_object_model *obj)
{
	ft_arrayclear(&obj->triangles, NULL);
	ft_arrayclear(&obj->vertices, free);
	ft_arrayclear(&obj->vertex_normals, free);
	ft_arrayclear(&obj->vertex_uv, free);
}

void	add_materials_to_scene(t_scene *scene, t_array mtl_file_data)
{
	size_t	i;
	size_t	j;
	t_array	materials;

	i = 0;
	while (i < mtl_file_data.len)
	{
		materials = ((t_mtl_file *)mtl_file_data.array[i])->material_array;
		j = 0;
		while (j < materials.len)
		{
			ft_arrayadd_back(&scene->mat, materials.array[j], destroy_material);
			j++;
		}
		i++;
	}
}

bool	process_obj_file(t_object_model *obj, char *obj_file,
		t_parser_ctx *ctx)
{
	char	*line;
	bool	status;

	line = get_next_line(ctx->fd);
	status = (ctx->fd != -1);
	while (line && status)
	{
		status = parse_obj_line(obj, line, obj_file, ctx);
		if (!status)
			printf("\t%s\n", line);
		free(line);
		line = get_next_line(ctx->fd);
		ctx->line_nb++;
	}
	clear_gnl(ctx->fd, line);
	return (status);
}
