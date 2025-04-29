NAME = particle-system

CC = gcc

SRC_DIR = src
OBJ_DIR = obj
LIB_DIR = lib

GLFW = $(LIB_DIR)/glfw/build/src/libglfw3.a
FREETYPE = $(LIB_DIR)/freetype/objs/.libs/libfreetype.a

HFLAGS  = -MMD -MP
CFLAGS  = -Wall -Wextra 
LDFLAGS = -lGL $(GLFW) -lm $(FREETYPE)

export MAKEFLAGS = "-j 8"

-include make/sources.mk
-include make/headers.mk
-include make/include.mk

CFLAGS += -I lib/glfw/include -I lib/glad/include -I lib/freetype/include
SOURCES += lib/glad/src/glad.c
SHADERS = $(shell find shaders -type f)

OBJECTS = $(patsubst $(SRC_DIR)/%,$(OBJ_DIR)/%,$(SOURCES:.c=.o))

DEBUG ?= 1

ifeq ($(DEBUG), 1)
	CFLAGS += -O0 -g
endif

all: $(NAME)

$(NAME): $(OBJECTS) $(GLFW) $(FREETYPE)
	$(CC) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(SHADERS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(HFLAGS) $(INCLUDE) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

$(GLFW):
	cmake -S $(LIB_DIR)/glfw/ -B $(LIB_DIR)/glfw/build -D GLFW_BUILD_WAYLAND=0
	make -C $(LIB_DIR)/glfw/build

$(FREETYPE):
	make -C $(LIB_DIR)/freetype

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
	@echo "---SHADERS: $(SHADERS)" | xargs -n1

format: files
	clang-format -i $(SOURCES) $(HEADERS)

.PHONY: all test clean fclean re run files print format

-include $(OBJECTS:.o=.d)
