SRC_DIR = src
INC_DIR = include
TARGET = breakdown

INCLUDES = -I$(INC_DIR)

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)

CXX = g++
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(SOURCES) $(INCLUDES) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)
	
echo:
	echo $(INCLUDES)