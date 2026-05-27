.name "Tiny Poke"
.comment "A tiny poke, then back to hiding."

# Pseudo-source: generated directly as .cor.
# Expected player number: 3.

loop:
    live %3
    st r1, 32
    ld %0, r16
    zjmp %:loop
