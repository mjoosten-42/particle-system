NAME = particle-system

CC = gcc

GLFW = glfw/build/src/libglfw3.a

HFLAGS  = -MMD -MP
CFLAGS  = -Wall -Wextra -I glfw/include -I glad/include
LDFLAGS = -lGL $(GLFW) -lm

SRC_DIR = src
OBJ_DIR = obj

export MAKEFLAGS = "-j 8"

-include make/sources.mk
-include make/headers.mk
-include make/include.mk

SOURCES += glad/src/glad.c

OBJECTS = $(patsubst $(SRC_DIR)/%,$(OBJ_DIR)/%,$(SOURCES:.c=.o))

DEBUG ?= 1

ifeq ($(DEBUG), 1)
	CFLAGS += -O0 -g
endif

all: $(NAME)

$(NAME): $(OBJECTS) $(GLFW)
	$(CC) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(HFLAGS) $(INCLUDE) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

$(GLFW):
	cmake -S glfw/ -B glfw/build -D GLFW_BUILD_WAYLAND=0
	make -C glfw/build

clean:
	$(RM) -r $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME) $(HOST)

re:
	$(MAKE) fclean
	$(MAKE) all

run: all
	./$(NAME)

files:
	./make/make_sources.sh

print: 
	@echo "---SOURCES: $(SOURCES)" | xargs -n1
	@echo "---HEADERS: $(HEADERS)" | xargs -n1
	@echo "---OBJECTS: $(OBJECTS)" | xargs -n1

format: files
	clang-format -i $(SOURCES) $(HEADERS)

.PHONY: all test clean fclean re run files print format

-include $(OBJECTS:.o=.d)
