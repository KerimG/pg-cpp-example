# Makefile for db_fetch
CXX := g++
CXXFLAGS := -std=c++17
PKG_CONFIG_PATH := /opt/homebrew/Cellar/libpq/17.4/lib/pkgconfig:/opt/homebrew/Cellar/postgresql@14/14.19/lib/postgresql@14/pkgconfig:$(PKG_CONFIG_PATH)

PKG_CONFIG := PKG_CONFIG_PATH=$(PKG_CONFIG_PATH) pkg-config
LIBS := $(shell $(PKG_CONFIG) --cflags --libs libpqxx libpq)

TARGET := db_fetch
SRC := main.cpp
CURSORTARGET := db_cursor

all: $(TARGET) $(CURSORTARGET)
cursor: $(CURSORTARGET)

$(TARGET): $(SRC)
	$(CXX) -o $@ $(SRC) $(CXXFLAGS) $(LIBS)

$(CURSORTARGET): main_cursor.cpp
	$(CXX) -o $@ main_cursor.cpp $(CXXFLAGS) $(LIBS)

clean:
	rm -f $(TARGET) $(CURSORTARGET)
