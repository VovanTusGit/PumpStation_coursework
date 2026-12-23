CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -pedantic

all:
	$(CXX) $(CXXFLAGS) main.cpp pump.cpp tank.cpp valve.cpp controller.cpp pressureSensor.cpp -o PumpStation.exe 

clean:
	rm -f PumpStation