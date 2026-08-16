NAME        = scop
BUILD_DIR   = build

all: $(NAME)

$(NAME):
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