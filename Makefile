# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fgargot <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/29 18:52:27 by fgargot           #+#    #+#              #
#    Updated: 2026/12/16 23:56:21 by fgargot          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
#
# Colors

COLOR_RED='\e[0;31m'
COLOR_GREEN='\e[0;32m'
COLOR_PURPLE='\e[0;35m'
COLOR_GREY='\e[0;37m'
COLOR_RESET='\e[0m'

MAKEFLAGS += --no-print-directory

NAME = miniRT
ifeq ($(DEBUG), true)
	CC = CCC_OVERRIDE_OPTIONS="\# O0 +-g" cc
else
	CC = cc
endif
OPTFLAGS = -O3 -march=native -flto -ffast-math -funroll-loops
CFLAGS   = -Wall -Wextra -Werror -MMD -MP $(OPTFLAGS)
LDFLAGS  = $(OPTFLAGS)
CLINK = -lSDL2 -lm
CLINK_BONUS = -lSDL2 -lm -lpthread
SRCDIR = src
OBJDIR = obj
INCDIR = includes
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
MLX_DIR = lib/MacroLibX
MLX = $(MLX_DIR)/libmlx.so
INCLUDE = -I$(INCDIR) -I$(LIBFT_DIR)/includes -I$(MLX_DIR)/includes
SRC =	bvh/bvh.c \
		bvh/bvh_aabb_object.c \
		bvh/bvh_init.c \
		bvh/bvh_split2.c \
		bvh/bvh_size.c \
		bvh/sah_split.c \
		bvh/sah_utils.c \
		camera/camera.c \
		hit/hit_bvh.c \
		hit/hit_bvh_utils.c \
		hit/ray.c \
		input/mouse_hooks.c \
		lighting/lighting_utils.c \
		parser/rt_parser/parser_utils.c \
		parser/rt_parser/parse_number.c \
		parser/rt_parser/parse_ambient.c \
		parser/rt_parser/parse_camera.c \
		renderer/drawer_utils.c \
		renderer/render_debug_props.c \
		veclib/veclib2_math.c \
		veclib/veclib2_math2.c \
		veclib/veclib3_math.c \
		veclib/veclib3_math2.c \
		veclib/veclib3_math3.c \
		matlib/matrix2.c \
		matlib/matrix3.c \
		matlib/matrix_utils.c \
		ui/ui_init.c \
		ui/helpers.c \
		ui/ui_draw.c \
		utils/polynom.c \
		utils/file_utils.c \
		utils/array_utils.c \
		utils/str_utils.c \
		utils/time_utils.c \
		utils/color.c 
SRC_MANDA = $(SRC) \
		main.c \
		bvh/bvh_aabb.c \
		bvh/bvh_split.c \
		bvh/bvh_utils.c \
		camera/move_camera.c \
		display/init_display.c \
		hit/hit.c \
		hit/hit_sphere.c \
		hit/hit_plane.c \
		hit/hit_cylinder.c \
		hit/hit_utils.c \
		lighting/lighting.c \
		input/hooks.c \
		input/mouse_hooks_editor.c \
		input/key_hooks_editor.c \
		parser/rt_parser/parser.c \
		parser/rt_parser/parse_light.c \
		parser/rt_parser/parse_sphere.c \
		parser/rt_parser/parse_plane.c \
		parser/rt_parser/parse_cylinder.c \
		renderer/drawer.c \
		renderer/drawer_pixel.c \
		renderer/render_debug.c \
		scene/scene.c \
		scene/scene_utils.c \
		ui/setup.c \
		ui/ui.c \
		ui/ui_helpers.c \
		ui/ui_slider_header.c \
		ui/ui_light.c \
		ui/setup2.c 
SRC_BONUS = $(SRC) \
		main_bonus.c \
		bvh/bvh_aabb_bonus.c \
		bvh/bvh_aabb_object_bonus.c \
		bvh/bvh_split_bonus.c \
		bvh/bvh_utils_bonus.c \
		camera/move_camera_bonus.c \
		display/init_display_bonus.c \
		input/hooks_bonus.c \
		input/mouse_hooks_editor_bonus.c \
		input/key_hooks_editor_bonus.c \
		input/button_handle_click_bonus.c \
		hit/hit_bonus.c \
		hit/hit_sphere_bonus.c \
		hit/hit_plane_bonus.c \
		hit/hit_cylinder_bonus.c \
		hit/hit_cone_bonus.c \
		hit/hit_hyperboloid_bonus.c \
		hit/hit_paraboloid_bonus.c \
		hit/hit_triangle_bonus.c \
		hit/hit_utils_bonus.c \
		lighting/bounce_bonus.c \
		lighting/bump_bonus.c \
		lighting/lighting_bonus.c \
		lighting/opacity_bonus.c \
		material/material_bonus.c \
		material/texture_bonus.c \
		parser/obj_parser/mat_parser_bonus.c \
		parser/obj_parser/mat_parser_file_bonus.c \
		parser/obj_parser/mat_parser_line_bonus.c \
		parser/obj_parser/obj_parser_bonus.c \
		parser/obj_parser/obj_parser_comp_bonus.c \
		parser/obj_parser/obj_parser_utils_bonus.c \
		parser/obj_parser/parse_material_bonus.c \
		parser/obj_parser/parse_material_props_bonus.c \
		parser/obj_parser/parse_material_props2_bonus.c \
		parser/obj_parser/parse_obj_face_bonus.c \
		parser/obj_parser/parse_obj_model_bonus.c \
		parser/obj_parser/parser_texture_bonus.c \
		parser/obj_parser/parser_texture_utils_bonus.c \
		parser/rt_parser/parser_bonus.c \
		parser/rt_parser/parse_sky_bonus.c \
		parser/rt_parser/parse_render_dist_bonus.c \
		parser/rt_parser/parse_light_bonus.c \
		parser/rt_parser/parse_sphere_bonus.c \
		parser/rt_parser/parse_plane_bonus.c \
		parser/rt_parser/parse_cylinder_bonus.c \
		parser/rt_parser/parse_cone_bonus.c \
		parser/rt_parser/parse_hyperboloid_bonus.c \
		parser/rt_parser/parse_paraboloid_bonus.c \
		parser/rt_parser/parse_triangle_bonus.c \
		parser/rt_parser/parse_texture_bonus.c \
		parser/rt_parser/parser_objects_bonus.c \
		parser/rt_parser/parser_split_bonus.c \
		renderer/drawer_bonus.c \
		renderer/drawer_utils_bonus.c \
		renderer/drawer_pixel_bonus.c \
		renderer/render_debug_bonus.c \
		scene/scene_bonus.c \
		scene/scene_utils_bonus.c \
		ui/ui_bonus.c \
		ui/setup_bonus.c \
		ui/setup2_bonus.c \
		ui/ui_helpers_bonus.c \
		ui/ui_slider_header_bonus.c \
		ui/ui_light_bonus.c \
		ui/ui_button_event_bonus.c \
		uv_mapping/uv_mapping_bonus.c \
		uv_mapping/uv_object_bonus.c
OBJ_MANDA = $(addprefix $(OBJDIR)/,$(SRC_MANDA:.c=.o))
OBJ_BONUS = $(addprefix $(OBJDIR)/,$(SRC_BONUS:.c=.o))

all: $(NAME)

manda: $(OBJ_MANDA) $(LIBFT) $(MLX)
	@echo -e 🔗$(COLOR_PURPLE) linking $(NAME) $@ $(COLOR_RED)
	@$(CC) $(LDFLAGS) $(CLINK) $^ -o $(NAME)
	@echo -e 📚$(COLOR_GREEN) $(NAME) $@ built $(COLOR_RESET)

bonus: $(OBJ_BONUS) $(LIBFT) $(MLX)
	@echo -e 🔗$(COLOR_PURPLE) linking $(NAME) $@ $(COLOR_RED)
	@$(CC) $(LDFLAGS) $(CLINK_BONUS) $^ -o $(NAME)
	@echo -e 📚$(COLOR_GREEN) $(NAME) $@ built $(COLOR_RESET)

$(MLX):
	@echo -e ⛏$(COLOR_PURPLE) building $@ $(COLOR_RESET)
	@make -j16 -C $(MLX_DIR) DEBUG=false
	@echo -e 📚$(COLOR_GREEN) $@ built $(COLOR_RESET)

$(LIBFT):
	@echo -e ⛏$(COLOR_PURPLE) building $@ $(COLOR_RESET)
	@make -C $(LIBFT_DIR)
	@echo -e 📚$(COLOR_GREEN) $@ built $(COLOR_RESET)

$(NAME): manda

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@echo -e 📜$(COLOR_PURPLE) compiling $< $(COLOR_RED)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@
	@echo -ne $(COLOR_RESET)

clean:
	@rm -rf $(OBJDIR) $(OBJDIR)_debug
	@make -C $(MLX_DIR) clean
	@make -C $(LIBFT_DIR) clean
	@echo -e $(COLOR_GREY) removed $(NAME) objects $(COLOR_RESET)

fclean: clean
	@rm -f $(NAME)
	@make -C $(MLX_DIR) fclean
	@make -C $(LIBFT_DIR) fclean
	@echo -e $(COLOR_GREY) removed $(NAME) objects $(COLOR_RESET)

re: fclean all

-include $(OBJ_MANDA:.o=.d)
-include $(OBJ_BONUS:.o=.d)

.PHONY: all manda bonus clean fclean re
