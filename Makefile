# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/09/09 10:54:16 by guillaumeco       #+#    #+#              #
#    Updated: 2024/09/09 11:58:56 by guillaumeco      ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
INCLUDE = -I philo.h
CC = gcc

CFLAGS = -Wall -Werror -Wextra -fsanitize=address
RM = rm -f
ECHO = echo

SOURCE =	dinner getters_setters init main monitor parsing \
			safe_functions synchro_utils utils write

SRCS = $(addsuffix .c, $(SOURCE))
OBJS = $(addsuffix .o, $(SOURCE))

GREEN = \033[0;32m
GREEN_BOLD = \033[1;32m
PINK = \033[1;35m
RED = \033[0;31m
RED_BOLD = \033[1;31m
MAGENTA = \033[0;35m
BLUE = \033[0;34m
ORANGE = \033[0;38;5;214m
YELLOW = \033[0;33m
WHITE_BG = \033[47m
CLOSE = \033[0m

COLOR = $(GREEN)

TOTAL_FILES 	:= $(words $(SOURCE))
CURRENT_FILE 	:= 0

define progress_bar
    @$(eval CURRENT_FILE=$(shell echo $$(($(CURRENT_FILE) + 1))))
    @printf "\r$(COLOR)Compiling philosophers... ⌛⌛⌛|%-$(TOTAL_FILES)s| %d/%d $(NC)" $$(for i in $$(seq 1 $(CURRENT_FILE)); do printf "███"; done) $(CURRENT_FILE) $(TOTAL_FILES)
    @if [ $(CURRENT_FILE) -eq $(TOTAL_FILES) ]; then echo "$(COLOR)\n\nPhilo prêt, tu peux lancer chef 👌\n$(CLOSE)"; fi
endef

all : $(NAME)

$(NAME) : $(OBJS)
	@$(CC) $(CFLAGS) $(INCLUDE) $(RLFLAGS) -o $(NAME) $(SRCS)

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDE)
	$(call progress_bar)

clean : 
	@$(RM) -r $(OBJS)
	@$(ECHO) "$(COLOR)[$(NAME)] obj files cleaned."


fclean : clean
	@$(RM) $(NAME)
	@$(ECHO) "$(COLOR)[$(NAME)] executable removed."

re : fclean all

.PHONY : all clean fclean re
