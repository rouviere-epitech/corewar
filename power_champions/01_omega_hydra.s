.name "Omega Hydra"
.comment "Live-flood hydra: multiplies, survives, and zero-bombs lanes."

# Pseudo-source: generated directly as .cor.
# Expected player number: 1.

    live %1
    ld %0, r16
    ld %42991616, r2
    ld %4097, r3
    ld %1, r4
    ld %218102537, r5
    ld %-524288, r7
    ld %0, r6
    live %1
    st r2, :seed_a
    st r3, :seed_a+4
    st r4, :seed_a+8
    st r5, :seed_a+12
    st r7, :seed_a+16
    fork %:seed_a
    live %1
    st r2, :seed_b
    st r3, :seed_b+4
    st r4, :seed_b+8
    st r5, :seed_b+12
    st r7, :seed_b+16
    fork %:seed_b
    live %1
    st r2, :seed_c
    st r3, :seed_c+4
    st r4, :seed_c+8
    st r5, :seed_c+12
    st r7, :seed_c+16
    fork %:seed_c
    live %1
    st r2, :seed_d
    st r3, :seed_d+4
    st r4, :seed_d+8
    st r5, :seed_d+12
    st r7, :seed_d+16
    fork %:seed_d
    live %1
    st r2, :seed_e
    st r3, :seed_e+4
    st r4, :seed_e+8
    st r5, :seed_e+12
    st r7, :seed_e+16
    fork %:seed_e
    live %1
    st r2, :seed_f
    st r3, :seed_f+4
    st r4, :seed_f+8
    st r5, :seed_f+12
    st r7, :seed_f+16
    fork %:seed_f
storm:
    live %1
    live %2
    live %3
    live %4
    live %5
    live %6
    live %1
    st r6, 476
    st r6, 452
    st r6, 428
    st r6, 404
    st r6, -476
    st r6, -452
    st r6, -428
    st r6, -404
    sti r6, %300, %152
    sti r6, %-300, %-152
    sti r6, %248, %120
    sti r6, %-248, %-120
    zjmp %:storm
seed_a:
    # 20 bytes reserved for boot code
seed_b:
    # 20 bytes reserved for boot code
seed_c:
    # 20 bytes reserved for boot code
seed_d:
    # 20 bytes reserved for boot code
seed_e:
    # 20 bytes reserved for boot code
seed_f:
    # 20 bytes reserved for boot code
