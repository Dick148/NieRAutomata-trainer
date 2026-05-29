CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDFLAGS  =

SRCDIR   = NieRAutomata
TARGET   = NieRAutomata_trainer

SOURCES  = $(SRCDIR)/NieRAutomata.cpp \
           $(SRCDIR)/Global_Init.cpp \
           $(SRCDIR)/GameInside.cpp \
           $(SRCDIR)/HOOK.cpp

OBJECTS  = $(SOURCES:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
