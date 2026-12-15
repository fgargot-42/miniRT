/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_parser_utils_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 21:05:51 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/15 21:09:44 by fgargot          ###   ########.fr       */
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

t_object_model	*new_object_model(t_data *data)
{
	t_object_model	*obj;

	obj = ft_calloc(1, sizeof(t_object_model));
	if (!obj)
		return (NULL);
	obj->materials = &data->scene->mtl_file_data;
	obj->triangles = ft_calloc(1, sizeof(t_array));
	*obj->triangles = ft_arraynew();
	obj->vertices = ft_arraynew();
	obj->vertex_normals = ft_arraynew();
	obj->vertex_uv = ft_arraynew();
	return (obj);
}

void	destroy_object_model(t_object_model **obj)
{
	ft_arrayclear((*obj)->triangles, free_object);
	free((*obj)->triangles);
	ft_arrayclear(&(*obj)->vertices, free);
	ft_arrayclear(&(*obj)->vertex_normals, free);
	ft_arrayclear(&(*obj)->vertex_uv, free);
	ft_arrayclear((*obj)->materials, free_mtl_file);
	ft_bzero(*obj, sizeof(t_object_model));
	free(*obj);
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

void	get_dir(char *filepath)
{
	char	*s;

	s = ft_strrchr(filepath, '/');
	if (s)
		s[1] = '\0';
}

t_object_comp	*process_obj_file(char *obj_file, t_parser_ctx *ctx)
{
	char			*line;
	bool			status;
	t_object_comp	*obj_comp;

	obj_comp = new_object_comp(obj_file);
	if (!obj_comp)
		return (NULL);
	obj_comp->object = new_object_model(ctx->data);
	ctx->fd = open_file_read(obj_file, "obj");
	get_dir(obj_file);
	line = get_next_line(ctx->fd);
	status = (ctx->fd != -1);
	while (line && status)
	{
		status = parse_obj_line(obj_comp->object, line, obj_file, ctx);
		free(line);
		if (!status)
		{
			ft_dprintf(2, "\t%s\n", line);
			destroy_object_comp(obj_comp);
			return (NULL);
		}
		line = get_next_line(ctx->fd);
		ctx->line_nb++;
	}
	clear_gnl(ctx->fd, line);
	return (obj_comp);
}
