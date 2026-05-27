.name "Final Boss 99"
.comment "Boss mode: run with -n 99 to live last and flood the arena."

# Pseudo-source: generated directly as .cor.
# Expected player number: 99.

    live %99
    ld %0, r16
    ld %42991616, r2
    ld %4097, r3
    ld %99, r4
    ld %218102537, r5
    ld %-524288, r7
    ld %0, r6
    live %99
    st r2, :boss_a
    st r3, :boss_a+4
    st r4, :boss_a+8
    st r5, :boss_a+12
    st r7, :boss_a+16
    fork %:boss_a
    live %99
    st r2, :boss_b
    st r3, :boss_b+4
    st r4, :boss_b+8
    st r5, :boss_b+12
    st r7, :boss_b+16
    fork %:boss_b
    live %99
    st r2, :boss_c
    st r3, :boss_c+4
    st r4, :boss_c+8
    st r5, :boss_c+12
    st r7, :boss_c+16
    fork %:boss_c
    live %99
    st r2, :boss_d
    st r3, :boss_d+4
    st r4, :boss_d+8
    st r5, :boss_d+12
    st r7, :boss_d+16
    fork %:boss_d
    live %99
    st r2, :boss_e
    st r3, :boss_e+4
    st r4, :boss_e+8
    st r5, :boss_e+12
    st r7, :boss_e+16
    fork %:boss_e
    live %99
    st r2, :boss_f
    st r3, :boss_f+4
    st r4, :boss_f+8
    st r5, :boss_f+12
    st r7, :boss_f+16
    fork %:boss_f
    live %99
    st r2, :boss_g
    st r3, :boss_g+4
    st r4, :boss_g+8
    st r5, :boss_g+12
    st r7, :boss_g+16
    fork %:boss_g
    live %99
    st r2, :boss_h
    st r3, :boss_h+4
    st r4, :boss_h+8
    st r5, :boss_h+12
    st r7, :boss_h+16
    fork %:boss_h
storm:
    live %1
    live %2
    live %3
    live %4
    live %5
    live %6
    live %99
    st r6, 508
    st r6, 484
    st r6, 460
    st r6, 436
    st r6, 412
    st r6, 388
    st r6, -508
    st r6, -484
    st r6, -460
    st r6, -436
    st r6, -412
    st r6, -388
    sti r6, %320, %180
    sti r6, %-320, %-180
    sti r6, %255, %244
    sti r6, %-255, %-244
    zjmp %:storm
boss_a:
    # 20 bytes reserved for boot code
boss_b:
    # 20 bytes reserved for boot code
boss_c:
    # 20 bytes reserved for boot code
boss_d:
    # 20 bytes reserved for boot code
boss_e:
    # 20 bytes reserved for boot code
boss_f:
    # 20 bytes reserved for boot code
boss_g:
    # 20 bytes reserved for boot code
boss_h:
    # 20 bytes reserved for boot code
