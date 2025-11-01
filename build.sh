#!/bin/bash

# Build the application using CMake
mkdir -p build
cd build
cmake ..
make

# Create a Flatpak bundle
flatpak-builder --repo=repo --force-clean build-dir ../manifest.json
flatpak build-bundle repo tron_saver_2d.flatpak com.example.Tron2DScreensaver

# Install the Flatpak bundle
flatpak install tron_saver_2d.flatpak
