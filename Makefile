CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

SRCS = main.cpp Date.cpp Client.cpp Chambre.cpp Hotel.cpp Reservation.cpp OutilsReservation.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = hotel

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

re: clean all
