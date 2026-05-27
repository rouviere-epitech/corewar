.name "Cycle Plague"
.comment "Forces cycle_to_die down while spreading live-loop drones."

# Pseudo-source: generated directly as .cor.
# Expected player number: 2.

    live %2
    ld %0, r16
    ld %42991616, r2
    ld %4097, r3
    ld %2, r4
    ld %218102537, r5
    ld %-524288, r7
    ld %0, r6
    live %2
    st r2, :plague_a
    st r3, :plague_a+4
    st r4, :plague_a+8
    st r5, :plague_a+12
    st r7, :plague_a+16
    fork %:plague_a
    live %2
    st r2, :plague_b
    st r3, :plague_b+4
    st r4, :plague_b+8
    st r5, :plague_b+12
    st r7, :plague_b+16
    fork %:plague_b
    live %2
    st r2, :plague_c
    st r3, :plague_c+4
    st r4, :plague_c+8
    st r5, :plague_c+12
    st r7, :plague_c+16
    fork %:plague_c
    live %2
    st r2, :plague_d
    st r3, :plague_d+4
    st r4, :plague_d+8
    st r5, :plague_d+12
    st r7, :plague_d+16
    fork %:plague_d
    live %2
    st r2, :plague_e
    st r3, :plague_e+4
    st r4, :plague_e+8
    st r5, :plague_e+12
    st r7, :plague_e+16
    fork %:plague_e
storm:
    live %1
    live %2
    live %3
    live %4
    live %5
    live %6
    live %2
    st r6, 508
    st r6, 492
    st r6, 460
    st r6, 444
    st r6, 380
    st r6, -508
    st r6, -492
    st r6, -460
    st r6, -444
    st r6, -380
    sti r6, %256, %255
    sti r6, %-256, %-255
    sti r6, %192, %191
    sti r6, %-192, %-191
    zjmp %:storm
plague_a:
    # 20 bytes reserved for boot code
plague_b:
    # 20 bytes reserved for boot code
plague_c:
    # 20 bytes reserved for boot code
plague_d:
    # 20 bytes reserved for boot code
plague_e:
    # 20 bytes reserved for boot code
