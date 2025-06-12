#!/bin/bash

git submodule init
git submodule update

cd lib/glm
cmake \
    -DGLM_BUILD_TESTS=OFF \
    -DBUILD_SHARED_LIBS=OFF \
    -B build .
cmake --build build -- all

cd -
cmake -B build .
cmake --build build

ln -s particle-system ./build/particle-system
ln -s renderdoc ~/renderdoc/bin/qrenderdoc
