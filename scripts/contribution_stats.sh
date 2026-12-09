#!/bin/sh
# Commits and lines per author - paste into COLLABORATION.md section 9.
git shortlog -sne --all
echo
git log --all --numstat --format='%an' | awk '
NF==1{a=$0}
NF==3{if($1 ~ /^[0-9]+$/ && $2 ~ /^[0-9]+$/){add[a]+=$1;del[a]+=$2}}
END{for(k in add) printf "%-25s +%d -%d\n",k,add[k],del[k]}'
