CXX = g++
CXXFLAGS = -std=c++17 -Wall -I. -pthread

SRCS = main.cpp \
       indexer/FileIdentifier.cpp \
       indexer/TextExtractor.cpp \
       indexer/TrigramIndex.cpp \
       indexer/Indexer.cpp \
       regex/Parser.cpp \
       regex/DerivativeRegex.cpp \
       utils/CLIUtils.cpp

BUILD_DIR = ../build
OBJS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
TARGET = $(BUILD_DIR)/reges

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
