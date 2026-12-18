#!/bin/sh
# Checks the output of the finished program

failures=0

check() {
    if [ "$2" = "$3" ]; then
        echo "pass  $1"
    else
        echo "FAIL  $1: expected \"$3\", but got \"$2\""
        failures=$((failures + 1))
    fi
}

after() {
    ./pointers_and_bubbles "$@" | sed -n 's/^After:  //p'
}

check "sorts the sample" "$(after)" "1 2 3 4 5 6 7 8 9"
check "sorts numbers, including negative ones" "$(after 10 -5 3 -5)" "-5 -5 3 10"
check "sorts in reverse" "$(after -r 1 3 2)" "3 2 1"
check "sorts words" "$(after -w pear fig apple)" "apple fig pear"
check "sorts words in reverse" "$(after -w -r pear fig apple)" "pear fig apple"
check "shows each swap" "$(./pointers_and_bubbles 2 3 1 | tr '\n' '/')" \
    "Before: 2 3 1//Pass 1/  2 [1 3]//Pass 2/  [1 2] 3//After:  1 2 3/2 swaps, 3 comparisons/"

for bad in abc 1.5 "" 99999999999999999999 2147483648 5x; do
    ./pointers_and_bubbles 1 "$bad" > /dev/null 2>&1
    check "rejects \"$bad\"" "$?" "1"
done

[ "$failures" -eq 0 ]
