NAME     = exams
CXX      = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -Iincludes -isystem third_party -MMD -MP

SRC_DIR  = src
OBJ_DIR  = obj

SRC      = main.cpp student.cpp course.cpp exam.cpp graph.cpp \
           university.cpp scheduler.cpp storage.cpp console.cpp
OBJ      = $(addprefix $(OBJ_DIR)/, $(SRC:.cpp=.o))
DEP      = $(OBJ:.o=.d)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

format:
	clang-format -i includes/*.h $(addprefix $(SRC_DIR)/, $(SRC))

lint:
	clang-tidy $(addprefix $(SRC_DIR)/, $(SRC)) -- -std=c++17 -Iincludes -isystem third_party

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEP)

.PHONY: all format lint clean fclean re
