# Project Name
TARGET = Pulsar

# Sources
CPP_SOURCES = Pulsar.cpp

# Library Locations
# Override these on the command line or via environment:
#   make LIBDAISY_DIR=~/path/to/libDaisy DAISYSP_DIR=~/path/to/DaisySP
LIBDAISY_DIR ?= ../../libDaisy
DAISYSP_DIR ?= ../../DaisySP

# Core location, and generic Makefile.
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile
