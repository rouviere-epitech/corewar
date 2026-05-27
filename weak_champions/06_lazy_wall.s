.name "Lazy Wall"
.comment "Builds a tiny zero wall around itself."

# Pseudo-source: generated directly as .cor.
# Expected player number: 6.

    ld %0, r2
loop:
    live %6
    st r2, 64
    st r2, -64
    zjmp %:loop
