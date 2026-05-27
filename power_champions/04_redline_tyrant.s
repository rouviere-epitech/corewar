.name "Redline Tyrant"
.comment "Pressure fighter: fast live storm, traps, and process flooding."

# Pseudo-source: generated directly as .cor.
# Expected player number: 4.

    live %4
    ld %0, r16
    ld %42991616, r2
    ld %4097, r3
    ld %4, r4
    ld %218102537, r5
    ld %-524288, r7
    ld %0, r6
    live %4
    st r2, :tyrant_a
    st r3, :tyrant_a+4
    st r4, :tyrant_a+8
    st r5, :tyrant_a+12
    st r7, :tyrant_a+16
    fork %:tyrant_a
    live %4
    st r2, :tyrant_b
    st r3, :tyrant_b+4
    st r4, :tyrant_b+8
    st r5, :tyrant_b+12
    st r7, :tyrant_b+16
    fork %:tyrant_b
    live %4
    st r2, :tyrant_c
    st r3, :tyrant_c+4
    st r4, :tyrant_c+8
    st r5, :tyrant_c+12
    st r7, :tyrant_c+16
    fork %:tyrant_c
    live %4
    st r2, :tyrant_d
    st r3, :tyrant_d+4
    st r4, :tyrant_d+8
    st r5, :tyrant_d+12
    st r7, :tyrant_d+16
    fork %:tyrant_d
    live %4
    st r2, :tyrant_e
    st r3, :tyrant_e+4
    st r4, :tyrant_e+8
    st r5, :tyrant_e+12
    st r7, :tyrant_e+16
    fork %:tyrant_e
storm:
    live %1
    live %2
    live %3
    live %4
    live %5
    live %6
    live %4
    st r6, 336
    st r6, 368
    st r6, 400
    st r6, 432
    st r6, 464
    st r6, 496
    st r6, -336
    st r6, -368
    st r6, -400
    st r6, -432
    sti r6, %310, %130
    sti r6, %-310, %-130
    sti r6, %170, %170
    sti r6, %-170, %-170
    zjmp %:storm
tyrant_a:
    # 20 bytes reserved for boot code
tyrant_b:
    # 20 bytes reserved for boot code
tyrant_c:
    # 20 bytes reserved for boot code
tyrant_d:
    # 20 bytes reserved for boot code
tyrant_e:
    # 20 bytes reserved for boot code
