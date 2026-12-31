#!/bin/bash
set -euo pipefail

git fetch
echo "git fetch completed."
git pull origin main --rebase
echo "git pull completed."
git push -f 
echo "git push completed."
