.name "Pulse Cannon"
.comment "Magenta artillery: mirrored shots at the IDX_MOD edge."

# Pseudo-source: these files are generated directly as .cor.
# Run with player number 2.

    live %2
    ld %2130719692, r2
    ld %1048592, r3
    ld %0, r16
loop:
    live %2
    st r2, 480
    st r2, 464
    st r2, 448
    xor r2, r3, r2
    st r2, -480
    fork %:left_battery
    ld %0, r16
    zjmp %:loop
left_battery:
    live %2
    sti r2, %-256, %-128
    sti r2, %-272, %-112
    fork %:right_battery
    ld %0, r16
    zjmp %:left_battery
right_battery:
    live %2
    sti r2, %256, %128
    sti r2, %272, %112
    ld %0, r16
    zjmp %:right_battery
