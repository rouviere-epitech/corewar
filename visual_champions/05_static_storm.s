.name "Static Storm"
.comment "Cyan noise field: mutates registers and sprays mirrored static."

# Pseudo-source: these files are generated directly as .cor.
# Run with player number 5.

    live %5
    ld %783138543, r2
    ld %16909320, r3
    ld %252645135, r4
    ld %0, r16
loop:
    live %5
    xor r2, r3, r2
    or r2, r4, r5
    st r5, 180
    st r2, 360
    st r5, -360
    add r3, r4, r3
    ld %0, r16
    zjmp %:loop
