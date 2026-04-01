CC := g++
TARGET := build/RobotSimulation
SRC_DIR := src
BUILD_DIR := build
DOC_DIR := doc
ZIPNAME := xkotuc02-xfrust00.zip
EXAMPLES_DIR := examples
ZIPFILES := $(DOC_DIR) $(EXAMPLES_DIR) $(SRC_DIR) Makefile README.txt
CXXFLAGS := -std=c++17 -Wall -Wextra

.PHONY: all run doxygen pack clean

all: $(TARGET)

$(TARGET): qmake_build
	@mkdir -p $(BUILD_DIR)
	@$(MAKE) -C $(BUILD_DIR) -f Makefile

run: all
	@$(BUILD_DIR)/$(TARGET)

qmake_build:
	@mkdir -p $(BUILD_DIR)
	@qmake $(SRC_DIR)/RobotSimulation.pro -o $(BUILD_DIR)/Makefile

doxygen:
	@doxygen $(DOC_DIR)/Doxyfile

pack:
	@zip -r $(ZIPNAME) $(ZIPFILES) $(SRC_DIR)/*.pro.\*

clean:
	@rm -rf $(BUILD_DIR) $(DOC_DIR)/html $(DOC_DIR)/latex
