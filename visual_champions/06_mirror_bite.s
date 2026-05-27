.name "Mirror Bite"
.comment "Red mirror jaws: bites forward and backward with changing teeth."

# Pseudo-source: these files are generated directly as .cor.
# Run with player number 6.

    live %6
    ld %1879961613, r2
    ld %286331153, r3
    ld %0, r16
loop:
    live %6
    st r2, 240
    st r2, -240
    sub r2, r3, r2
    st r2, 408
    st r2, -408
    fork %:jaw
    ld %0, r16
    zjmp %:loop
jaw:
    live %6
    sti r2, %180, %-72
    sti r2, %-180, %72
    ld %0, r16
    zjmp %:jaw
