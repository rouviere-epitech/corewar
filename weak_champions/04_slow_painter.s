.name "Slow Painter"
.comment "Paints two far bytes and hopes nobody notices."

# Pseudo-source: generated directly as .cor.
# Expected player number: 4.

    ld %195948557, r2
    ld %0, r16
loop:
    live %4
    st r2, 180
    st r2, -180
    zjmp %:loop
