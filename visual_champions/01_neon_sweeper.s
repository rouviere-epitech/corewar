.name "Neon Sweeper"
.comment "Fast green scanner: forks and paints hot rails around itself."

# Pseudo-source: these files are generated directly as .cor.
# Run with player number 1.

    live %1
    ld %301928959, r2
    ld %65537, r3
    ld %0, r16
loop:
    live %1
    st r2, 220
    st r2, 244
    st r2, 268
    add r2, r3, r2
    st r2, 292
    fork %:drone_a
    ld %0, r16
    zjmp %:loop
drone_a:
    live %1
    st r2, -220
    st r2, -244
    st r2, -268
    fork %:drone_b
    ld %0, r16
    zjmp %:drone_a
drone_b:
    live %1
    sti r2, %160, %64
    sti r2, %176, %80
    ld %0, r16
    zjmp %:drone_b
