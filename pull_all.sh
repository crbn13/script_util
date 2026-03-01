#!/bin/bash

for dir in ~/git/*; do (cd "$dir" && pwd && git fetch && echo ""); done
for dir in ~/git/*; do (cd "$dir" && pwd && git status -s && echo ""); done
