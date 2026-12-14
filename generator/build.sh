#!/bin/sh
# Rebuild the library and the generator, then render every profile.
# libv90modem: https://github.com/v9x-labs/libv90modem, commit b1db83aaf6cf2ec4bc6a47c816aa6b5c7908a39c (version 0.9.1)
set -e
git clone https://github.com/v9x-labs/libv90modem
(cd libv90modem && git checkout b1db83aaf6cf2ec4bc6a47c816aa6b5c7908a39c && make)
cc -std=c99 -O2 -Wall -Wextra -Ilibv90modem/include -o gen_handshake gen_handshake.c libv90modem/build/libv90modem.a -lm
for p in bell103 v21 bell212a v22 v22bis v32 v32bis v34_28800 v34_33600 v90 v92; do
  ./gen_handshake $p $p > $p.log
done
