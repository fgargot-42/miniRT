/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_parser_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabarrer <mabarrer@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 19:14:06 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/12 23:35:23 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "material_bonus.h"
#include "parser_bonus.h"
#include "miniRT_bonus.h"
#include <unistd.h>

t_array	*find_mtl_array(t_object_model *obj);

static t_material	*get_material(char *line, t_object_model *obj)
{
	char	**split;
	size_t	i;
	t_array	*materials;

	split = ft_split_by_whitespace(line);
	if (!split)
		return (NULL);
	materials = find_mtl_array(obj);
	if (!materials)
		return (NULL);
	i = 0;
	while (i < materials->len)
	{
		if (!ft_strcmp(((t_material *)materials->array[i])->name, split[1]))
			break ;
		i++;
	}
	free_str_array(split);
	return (materials->array[i]);
}

bool	parse_obj_line(t_object_model *obj, char *line, char *obj_path,
	t_parser_ctx *ctx)
{
	bool				status;

	status = true;
	if (!ctx->current_mat)
		ctx->current_mat = create_material(ctx->data);
	if (!ctx->current_mat)
		return (false);
	if (line[ft_strlen(line) - 1] == '\n')
		line[ft_strlen(line) - 1] = '\0';
	if (!ft_strncmp(line, "mtllib", 6))
		status = import_materials(line, obj, obj_path, ctx);
	else if (!ft_strncmp(line, "usemtl", 6))
		ctx->current_mat = get_material(line, obj);
	else if (!ft_strncmp(line, "vn", 2))
		status = parse_normal(line, &obj->vertex_normals, ctx->line_nb);
	else if (!ft_strncmp(line, "vt", 2))
		status = parse_texture(line, &obj->vertex_uv, ctx->line_nb);
	else if (!ft_strncmp(line, "v", 1))
		status = parse_vertex(line, &obj->vertices, ctx->line_nb);
	else if (!ft_strncmp(line, "f", 1))
		status = parse_face(line, obj, ctx->current_mat, ctx->line_nb);
	if (!status)
		ft_dprintf(2, "Error: Line %d: Parsing failed\n\t%s\n",
				ctx->line_nb, line);
	return (status);
}

static bool	parse_obj_elements(char **split, t_parser_ctx *ctx,
		t_scene *scene, t_object_model *obj)
{
	bool	status;
	char	*line;
	char	*obj_file;

	obj_file = split[2];
	if (split[2][0] != '/')
		obj_file = ft_strjoin(ctx->rt_path, split[2]);
	ctx->fd = open_file_read(obj_file, "obj");
	line = ft_strrchr(obj_file, '/');
	if (line)
		line[1] = '\0';
	status = process_obj_file(obj, obj_file, ctx);
	if (status)
		add_triangles_to_scene(scene, obj->triangles);
	if (obj_file != split[2])
		free(obj_file);
	return (status);
}

static void	init_ctx(t_parser_ctx *obj_ctx, t_parser_ctx *ctx, t_data *data)
{
	ft_bzero(obj_ctx, sizeof(t_parser_ctx));
	obj_ctx->data = data;
	obj_ctx->mlx = data->mlx;
	obj_ctx->rt_path = ctx->rt_path;
	obj_ctx->line_nb = 1;
}

int	parse_obj_file(char *file, t_data *data, t_parser_ctx *ctx)
{
	int				status;
	char			**split;
	t_object_model	obj;
	t_parser_ctx	obj_ctx;

	status = 1;
	init_ctx(&obj_ctx, ctx, data);
	init_object_model(&obj, data);
	split = rt_parser_split(file, (char []){9, 10, 11, 12, 13, ' ', '\0'});
	if (!split)
		return (0);
	if (check_array_size(split, 3, "obj", ctx->line_nb))
	{
		free_str_array(split);
		return (0);
	}
	printf("Parsing object file: %s\n", split[2]);
	parse_vector(split[1], &obj.position, "obj", ctx->line_nb);
	if (split[3])
		status = parse_obj_tex_file(&obj, ctx->rt_path, split[3], data->mlx);
	status &= parse_obj_elements(split, &obj_ctx, data->scene, &obj);
	destroy_object_model(&obj);
	free_str_array(split);
	return (2 * status);
}
