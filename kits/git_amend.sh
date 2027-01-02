#!/bin/bash
set -euo pipefail

git commit --amend --no-edit    
echo "git commit amended."
git push -f 
echo "git push completed."
