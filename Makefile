NAME	=	so_long

MAKEFLAGS +=	--silent
AR =		ar rcs
RM =		rm -rf
CC =		gcc
INCLUDE =	include
CFLAGS	=	-Wall -Wextra -Werror -g3

FILES = so_long mapping key_handling utils level quit_game init \
		check_errors check_map_errors movements animations ft_itoa \
		check_char
	
SRCS_DIR = src/
SRCS = $(addprefix $(SRCS_DIR), $(addsuffix .c, $(FILES)))

OBJS_DIR = obj/
OBJS = $(addprefix $(OBJS_DIR), $(addsuffix .o, $(FILES)))

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	@mkdir -p $(OBJS_DIR)
	@$(CC) $(CFLAGS) $(INCLUDE) mlx/libmlx_Linux.a -lXext -lX11 -lm -lz -c $< -o $@

$(NAME): ${OBJS}
		cd ./mlx && ./configure && $(MAKE)
		$(CC) ${OBJS} mlx/libmlx_Linux.a -lXext -lX11 -lm -lz -o $(NAME) 

all:	${NAME}

clean:
	@$(RM) $(OBJS_DIR)


fclean:
	@$(RM) $(NAME)
	@$(MAKE) --no-print-directory clean
		
re:	fclean all

.PHONY: all clean fclean re