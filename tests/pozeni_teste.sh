#!/usr/bin/env bash
for test in $@
do
    printf "  🐇 %-40s" $(basename ${test})
    if output=$($test 2>&1)
    then 
    echo "👉  ✔️"
    else 
    echo "👉  ❌"
    echo "$output"
    exit 0
    fi
done
printf "🎉 Prestali smo vse teste❗ 🎊\n"