#!/bin/sh
# Builds the library with the bit-banged port and checks it against a simulated I2C receiver.
set -e
cd "$(dirname "$0")/.."
T=$(mktemp -d)
gcc -std=c89 -pedantic -Wall -Wextra -c htmteq209a.c -o "$T/core.o"
gcc -std=c89 -Wall -Wextra -include test/pins.h -c port/htm_port_softi2c.c -o "$T/port.o"
gcc -std=c89 -Wall -Wextra test/test.c "$T/core.o" "$T/port.o" -o "$T/test"
"$T/test"
rm -r "$T"
