/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   obj_parser_comp_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 20:41:54 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/15 21:47:41 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT_bonus.h"
#include "material_bonus.h"
#include "parser_bonus.h"

void	destroy_object_comp(void *obj)
{
	t_object_comp	*obj_comp;

	obj_comp = (t_object_comp *)obj;
	if (obj_comp->position)
		free(obj_comp->position);
	if (obj_comp->object)
		destroy_object_model(&obj_comp->object);
	if (obj_comp->file_path)
		free(obj_comp->file_path);
	ft_bzero(obj_comp, sizeof(t_object_comp));
	free(obj_comp);
}

t_object_comp	*new_object_comp(char *filepath)
{
	t_object_comp	*obj;

	obj = ft_calloc(1, sizeof(t_object_comp));
	if (obj)
	{
		obj->file_path = ft_strdup(filepath);
		obj->capacity = 4;
		obj->position = ft_calloc(obj->capacity, sizeof(t_vec3));
	}
	return (obj);
}

t_object_comp 	*get_object_comp(char *filepath, t_scene *scene)
{
	size_t			i;

	i = 0;
	while (i < scene->object_comp.len)
	{
		if (!ft_strcmp(filepath,
					((t_object_comp *)scene->object_comp.array[i])->file_path))
			return ((t_object_comp *)scene->object_comp.array[i]);
		i++;
	}
	return (NULL);
}

bool	add_new_position(t_object_comp	*obj, t_vec3 position)
{
	t_vec3	*old_positions;

	obj->count++;
	if (obj->count > obj->capacity)
	{
		old_positions = obj->position;
		obj->capacity *= 2;
		obj->position = ft_calloc(obj->capacity, sizeof(t_vec3));
		if (obj->position)
		{
			if (old_positions)
				ft_memmove(obj->position, old_positions,
						sizeof(t_vec3) * (obj->count - 1));
		}
		free(old_positions);
	}
	if (obj->position)
		obj->position[obj->count - 1] = position;
	return (obj->position != NULL);
}

bool	add_objects_to_scene(t_scene *scene)
{
	size_t			i;
	size_t			j;
	size_t			k;
	t_object_comp	*objc;
	t_object		*tri;
	
	i = 0;
	while (i < scene->object_comp.len)
	{
		j = 0;
		objc = ((t_object_comp *)scene->object_comp.array[i]);
		while(j < objc->count)
		{
			k = 0;
			while (k < objc->object->triangles->len)
			{
				tri = ft_calloc(1, sizeof(t_object));
				if (!tri)
					return (false);
				ft_memcpy(tri, ((t_object *)objc->object->triangles->array[k]),
						sizeof(t_object));
				tri->position = vec3_add(tri->position, objc->position[j]);
				ft_arrayadd_back(&scene->objects, tri, free_object);
				k++;
			}
			j++;
		}
		i++;
	}
	return (true);
}
