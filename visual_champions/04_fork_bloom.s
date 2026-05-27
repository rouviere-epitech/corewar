.name "Fork Bloom"
.comment "Blue flower: several petals fork and pulse around the core."

# Pseudo-source: these files are generated directly as .cor.
# Run with player number 4.

    live %4
    ld %1437226410, r2
    ld %0, r16
loop:
    live %4
    st r2, 200
    st r2, -200
    fork %:petal_one
    ld %0, r16
    zjmp %:loop
petal_one:
    live %4
    st r2, 300
    st r2, 320
    fork %:petal_two
    ld %0, r16
    zjmp %:petal_one
petal_two:
    live %4
    st r2, -300
    st r2, -320
    fork %:petal_three
    ld %0, r16
    zjmp %:petal_two
petal_three:
    live %4
    st r2, 420
    st r2, -420
    ld %0, r16
    zjmp %:petal_three
