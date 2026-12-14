NAME     := matrix
CXX      := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++17

SRCDIR   := srcs
SRCS := main.cpp $(wildcard tests/*.cpp)
OBJS     := $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

run: ./$(NAME)
	./$(NAME)

.PHONY: all clean fclean re