CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
BUILD_DIR = build
TARGET = $(BUILD_DIR)/pos_app

SRCS = src/main.cpp src/Product.cpp src/Inventory.cpp \
       src/Transaction.cpp src/Receipt.cpp src/SalesManager.cpp
OBJS = $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/main.o: include/Product.h include/Inventory.h include/SalesManager.h
$(BUILD_DIR)/Product.o: include/Product.h
$(BUILD_DIR)/Inventory.o: include/Inventory.h include/Product.h
$(BUILD_DIR)/Transaction.o: include/Transaction.h include/CartItem.h
$(BUILD_DIR)/Receipt.o: include/Receipt.h include/Transaction.h include/CartItem.h
$(BUILD_DIR)/SalesManager.o: include/SalesManager.h include/Inventory.h include/Transaction.h include/Receipt.h include/CartItem.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all run clean