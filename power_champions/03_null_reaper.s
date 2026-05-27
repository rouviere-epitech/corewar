.name "Null Reaper"
.comment "Aggressive core-clearer with many synchronized live drones."

# Pseudo-source: generated directly as .cor.
# Expected player number: 3.

    live %3
    ld %0, r16
    ld %42991616, r2
    ld %4097, r3
    ld %3, r4
    ld %218102537, r5
    ld %-524288, r7
    ld %0, r6
    live %3
    st r2, :reap_a
    st r3, :reap_a+4
    st r4, :reap_a+8
    st r5, :reap_a+12
    st r7, :reap_a+16
    fork %:reap_a
    live %3
    st r2, :reap_b
    st r3, :reap_b+4
    st r4, :reap_b+8
    st r5, :reap_b+12
    st r7, :reap_b+16
    fork %:reap_b
    live %3
    st r2, :reap_c
    st r3, :reap_c+4
    st r4, :reap_c+8
    st r5, :reap_c+12
    st r7, :reap_c+16
    fork %:reap_c
    live %3
    st r2, :reap_d
    st r3, :reap_d+4
    st r4, :reap_d+8
    st r5, :reap_d+12
    st r7, :reap_d+16
    fork %:reap_d
    live %3
    st r2, :reap_e
    st r3, :reap_e+4
    st r4, :reap_e+8
    st r5, :reap_e+12
    st r7, :reap_e+16
    fork %:reap_e
storm:
    live %1
    live %2
    live %3
    live %4
    live %5
    live %6
    live %3
    st r6, 360
    st r6, 388
    st r6, 416
    st r6, 444
    st r6, 472
    st r6, -360
    st r6, -388
    st r6, -416
    st r6, -444
    st r6, -472
    sti r6, %200, %200
    sti r6, %-200, %-200
    sti r6, %255, %1
    sti r6, %-255, %-1
    zjmp %:storm
reap_a:
    # 20 bytes reserved for boot code
reap_b:
    # 20 bytes reserved for boot code
reap_c:
    # 20 bytes reserved for boot code
reap_d:
    # 20 bytes reserved for boot code
reap_e:
    # 20 bytes reserved for boot code
