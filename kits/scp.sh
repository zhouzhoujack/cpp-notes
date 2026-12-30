#! /bin/bash

echo $1
scp -r ai0317@rd86dev1:~/$1 ./
scp -r ./$1 ai0317@rd0dev3:~/