INSTALL_PATH?=/usr/local/bin
CC=g++
CFLAGS=-c -Wall
LDFLAGS=-lzip -ljson-c
BUILD_DIR = build
SOURCES := $(shell find ./src -wholename "./src/*.cpp")
SOURCE_DIRS := $(shell find ./src -type d)
OBJECTS := $(patsubst ./src/%.cpp,./$(BUILD_DIR)/%.o,$(SOURCES))
OBJECT_DIRS := $(patsubst ./src/%,./$(BUILD_DIR)/%,$(SOURCE_DIRS))

ifdef DEBUG
	CFLAGS += -g
else 
	CFLAGS += -O2
endif

build/dev-bin: $(OBJECTS)
	$(CC) -o $@ $(OBJECTS) $(LDFLAGS) 
	
$(BUILD_DIR)/%.o : src/%.cpp $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR) ${OBJECT_DIRS}

clean:
	rm -rf $(BUILD_DIR)

install: build/dev-bin
	cp -f build/dev-bin $(INSTALL_PATH)/engeecodegen