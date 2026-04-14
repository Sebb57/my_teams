BUILD_DIR = build

SERVER = myteams_server
CLI = myteams_cli

all:
	cmake -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)

clean:
	cmake --build $(BUILD_DIR) --target clean

fclean: clean
	rm -rf $(BUILD_DIR)

re: fclean all

.PHONY: all clean fclean re