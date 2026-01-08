#!/bin/bash
# env.sh - Environment variables for Fledge
# Load this file with: source env.sh

# Fledge installation root
export FLEDGE_ROOT=/home/cktakahasi/Apps/fledge

# Path to Fledge executables
export PATH=$FLEDGE_ROOT/bin:$PATH

# Path to Fledge plugins (South, North, Common)
export FLEDGE_PLUGIN_PATH=$FLEDGE_ROOT/plugins/south:$FLEDGE_ROOT/plugins/north:$FLEDGE_ROOT/plugins/common

# Path to Fledge configuration files
export FLEDGE_DATA=$FLEDGE_ROOT/data
export FLEDGE_LOGS=$FLEDGE_ROOT/log
export FLEDGE_CACHE=$FLEDGE_ROOT/cache

# Python environment for Fledge GUI
export PYTHONPATH=$FLEDGE_ROOT/python:$PYTHONPATH

# Optional: enable verbose logging for Fledge CLI
export FLEDGE_VERBOSE=true

# Optional: Force UTF-8 locale (sometimes needed)
export LC_ALL=en_US.UTF-8
export LANG=en_US.UTF-8

echo "Fledge environment variables loaded."

