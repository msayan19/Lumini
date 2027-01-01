#!/bin/bash
if [[ "$1" == "TEST" || "$1" == "test" ]]; then
    echo "Starting Test Build..."
    echo "----------------------"
    echo ""
    make all || echo "build failed"
    echo "----------------------"
    echo ""
    make clean && echo "cleaned build Artifacts"
elif [[ "$1" == "CLEAN" || "$1" == "clean" ]]; then
    echo "Cleaning Up Build Artifcats..."
    echo "----------------------"
    echo ""
    make clean && echo "cleaned build Artifacts"
    exit 0
else 
    echo "Starting Normal Build..."
    echo "----------------------"
    echo ""
    make all || echo "build failed"
fi   