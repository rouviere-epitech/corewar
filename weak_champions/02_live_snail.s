.name "Live Snail"
.comment "Only says live forever, very slowly."

# Pseudo-source: generated directly as .cor.
# Expected player number: 2.

loop:
    live %2
    ld %0, r16
    zjmp %:loop
