CC=g++
CFLAGS=-c -Wall
LDFLAGS=-lzip -ljson-c
BUILD_DIR = build
SOURCES := $(shell find . -wholename "./src/*.cpp")
OBJECTS := $(patsubst ./src/%.cpp,./$(BUILD_DIR)/%.o,$(SOURCES))

ifdef RELEASE
	CFLAGS += -O2
else 
	CFLAGS += -g
endif

build/dev-bin: $(OBJECTS)
	$(CC) -o $@ $(OBJECTS) $(LDFLAGS) 
	
$(BUILD_DIR)/%.o : src/%.cpp $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)