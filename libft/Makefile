NAME = libft.a

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror

# clear
RM = rm -f

# source and heading
SRCS =  get_next_line.c get_next_line_utils.c ft_printf.c ft_printf_string.c ft_hexadecimal.c ft_printf_character.c ft_printf_unsigned.c ft_printf_number.c ft_printf_pointer.c ft_split.c ft_striteri.c ft_strtrim.c ft_itoa.c ft_strmapi.c ft_putchar_fd.c ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_strjoin.c ft_substr.c ft_strdup.c ft_calloc.c ft_atoi.c ft_strnstr.c ft_bzero.c ft_tolower.c ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c ft_isprint.c ft_memcpy.c ft_memmove.c ft_memset.c ft_strlcat.c ft_strlcpy.c ft_strlen.c ft_toupper.c ft_strchr.c ft_strrchr.c ft_strncmp.c ft_memchr.c ft_memcmp.c
SRCS_B = ft_lstmap.c ft_lstiter.c ft_lstnew.c ft_lstadd_front.c ft_lstsize.c ft_lstlast.c ft_lstadd_back.c ft_lstdelone.c ft_lstclear.c
OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(SRCS_B:.c=.o)

# Main Rule
all: $(NAME)

# static library
${NAME}:	${OBJS}
	ar rsc ${NAME} ${OBJS}

bonus:	${BONUS_OBJS}
	ar rsc ${NAME} ${BONUS_OBJS}
# Rule for compiling .c into .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# cleaning object files
clean:
	$(RM) $(OBJS)

# complete cleaning
fclean: clean
	$(RM) $(NAME)

# rebuild everything
re: fclean all

.PHONY: all bonus clean fclean re