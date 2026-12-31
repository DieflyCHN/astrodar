CXX ?= c++
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Wpedantic
LDFLAGS ?=
LDLIBS ?= -pthread
FTXUI_PREFIX ?= $(shell brew --prefix ftxui 2>/dev/null)
ifneq ($(strip $(FTXUI_PREFIX)),)
CXXFLAGS += -I$(FTXUI_PREFIX)/include
LDFLAGS += -L$(FTXUI_PREFIX)/lib -Wl,-rpath,$(FTXUI_PREFIX)/lib
endif
LDLIBS += -lftxui-component -lftxui-dom -lftxui-screen

TARGET := astrodar
SOURCES := linux-astrodar.cpp localization.cpp location_config.cpp time_zone_reference.cpp earth_orientation.cpp solar_model.cpp solar_time.cpp solar_events.cpp moon_model.cpp moon_events.cpp topocentric_coordinates.cpp sun_moon_geometry.cpp elp82b_model.cpp elp82b_embedded.cpp solar_terms.cpp time_scales.cpp
TEST_TARGET := .build/sun_moon_geometry_test
TEST_SOURCES := tests/sun_moon_geometry_test.cpp earth_orientation.cpp solar_model.cpp moon_model.cpp topocentric_coordinates.cpp sun_moon_geometry.cpp elp82b_model.cpp elp82b_embedded.cpp time_scales.cpp

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SOURCES) vsop87d_earth.inc
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $(SOURCES) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_SOURCES) astronomical_constants.hpp
	mkdir -p .build
	$(CXX) $(CXXFLAGS) -I. -o $@ $(TEST_SOURCES)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
