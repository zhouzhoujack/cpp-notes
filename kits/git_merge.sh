#!/bin/bash

echo "start merge master..."

echo "git fetch..."
git fetch
echo "git fetch done."

echo "git pull..."
git pull origin master --rebase
echo "git pull done."

echo "git push..."
git push -f 
echo "git push done."

echo "merge master done."