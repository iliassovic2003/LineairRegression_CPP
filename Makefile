# ============================================================================ #
#                               LINEAR REGRESSION                              #
# ============================================================================ #

PURPLE    = \033[0;35m
BLUE      = \033[0;34m
GREEN     = \033[0;32m
RED       = \033[0;31m
YELLOW    = \033[0;33m
CYAN      = \033[0;36m
RESET     = \033[0m

TRAIN_EXE    = train
PREDICT_EXE  = predict
PLOT_EXE     = plot

SRC_DIR      = srcs
INC_DIR      = include

TRAIN_SRCS   = $(SRC_DIR)/trainModel.cpp $(SRC_DIR)/linearRegression.cpp
PREDICT_SRCS = $(SRC_DIR)/predictPrice.cpp $(SRC_DIR)/linearRegression.cpp
PLOT_SRCS    = $(SRC_DIR)/plotUtils.cpp $(SRC_DIR)/linearRegression.cpp

TRAIN_OBJS   = $(TRAIN_SRCS:.cpp=.o)
PREDICT_OBJS = $(PREDICT_SRCS:.cpp=.o)
PLOT_OBJS    = $(PLOT_SRCS:.cpp=.o)

CXX       = clang++
INCLUDES  = -I$(INC_DIR)
CXXFLAGS  = -Wall -Wextra -Werror -std=c++17

all: $(TRAIN_EXE) $(PREDICT_EXE) $(PLOT_EXE)
	@echo "\n$(CYAN)Usage:$(RESET)"
	@echo "  ./$(TRAIN_EXE)    - Train the model with data.csv"
	@echo "  ./$(PREDICT_EXE)  - Predict car prices using trained model"
	@echo "  ./$(PLOT_EXE)     - Build visualization tool"

$(TRAIN_EXE): $(TRAIN_OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(TRAIN_EXE) $(TRAIN_OBJS)

$(PREDICT_EXE): $(PREDICT_OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(PREDICT_EXE) $(PREDICT_OBJS)

BOOST_DIR     = /home/izahr/goinfre/boost_local
BOOST_INCLUDE = -I$(BOOST_DIR)/include
BOOST_LIBDIR  = -L$(BOOST_DIR)/lib
BOOST_LIBS    = -lboost_iostreams -lboost_system -lboost_filesystem

$(PLOT_EXE): check-gnuplot $(PLOT_OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(BOOST_INCLUDE) -o $(PLOT_EXE) $(PLOT_OBJS) $(BOOST_LIBDIR) $(BOOST_LIBS) -Wl,-rpath,$(BOOST_DIR)/lib

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

check-gnuplot:
	@if ! command -v gnuplot >/dev/null 2>&1; then \
		echo "$(RED)Error: gnuplot is not installed!$(RESET)"; \
		exit 1; \
	fi
	@echo "$(GREEN)✓ gnuplot found$(RESET)"

clean:
	@rm -f $(TRAIN_OBJS) $(PREDICT_OBJS) $(PLOT_OBJS)
	@echo "$(YELLOW)✓ Object files cleaned$(RESET)"

fclean: clean
	@rm -f $(TRAIN_EXE) $(PREDICT_EXE) $(PLOT_EXE)
	@echo "$(RED)✓ Executables removed$(RESET)"
	@rm -f thetas.txt

re: fclean all

help:
	@echo "$(CYAN)Linear Regression Project Makefile$(RESET)"
	@echo ""
	@echo "$(GREEN)Available targets:$(RESET)"
	@echo "  all     - Build train, predict and visualization programs"
	@echo "  clean   - Remove object files"
	@echo "  fclean  - Remove object files and executables"
	@echo "  re      - Rebuild everything from scratch"
	@echo "  help    - Show this help message"
	@echo ""
	@echo "$(CYAN)Programs:$(RESET)"
	@echo "  $(TRAIN_EXE)   - Train linear regression model on data.csv"
	@echo "  $(PREDICT_EXE) - Predict car prices using trained model"
	@echo "  $(PLOT_EXE)    - Visualize data and regression line"
	@echo ""
	@echo "$(YELLOW)Note: Plot program requires gnuplot and Boost libraries$(RESET)"

.PHONY: all clean fclean re help plot check-gnuplot