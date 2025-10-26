CC=g++
CFLAGS=-c -Wall
LDFLAGS=
BUILD_DIR = build

ifdef RELEASE
	CFLAGS += -O2
else 
	CFLAGS += -g
endif

build/dev-bin: $(BUILD_DIR)/main.o
	$(CC) $(LDFLAGS) -o $@ $^
	
$(BUILD_DIR)/%.o : src/%.cpp $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)