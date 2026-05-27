.name "Confused Radio"
.comment "Mostly makes noise, sometimes remembers to live."

# Pseudo-source: generated directly as .cor.
# Expected player number: 5.

loop:
    aff r1
    live %5
    ld %0, r16
    zjmp %:loop
