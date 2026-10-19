NAME        = scop
BUILD_DIR   = build
INC_DIR = include/
SRC_DIR = src/

SRCS  = $(SRC_DIR)main.cpp \
		$(SRC_DIR)Matrix4.cpp \
		$(SRC_DIR)Mesh.cpp \
		$(SRC_DIR)pipelineShader.cpp \
		$(SRC_DIR)QWidget.cpp \

INC   = $(INC_DIR)Matrix4.hpp \
		$(INC_DIR)Mesh.hpp \
		$(INC_DIR)pipelineShader.hpp \
		$(INC_DIR)QWidget.hpp \
		$(INC_DIR)Vertex.hpp
			
all: $(NAME)

$(NAME): $(SRCS) $(INC)
	@cmake -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release
	@cmake --build $(BUILD_DIR)
	@cp $(BUILD_DIR)/$(NAME) .

deps:
	@echo "Installazione dipendenze di sistema..."
	sudo apt-get update && sudo apt-get install -y \
		build-essential \
		cmake \
		qt6-base-dev \
		libgl1-mesa-dev \
		libxkbcommon-dev

clean:
	@rm -rf $(BUILD_DIR)

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all deps clean fclean re