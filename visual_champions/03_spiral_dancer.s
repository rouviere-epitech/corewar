.name "Spiral Dancer"
.comment "Golden spiral: writes diagonal-looking trails via STI sums."

# Pseudo-source: these files are generated directly as .cor.
# Run with player number 3.

    live %3
    ld %16755285, r2
    ld %196611, r3
    ld %0, r16
loop:
    live %3
    sti r2, %96, %96
    sti r2, %128, %64
    sti r2, %160, %32
    add r2, r3, r2
    fork %:arm_a
    ld %0, r16
    zjmp %:loop
arm_a:
    live %3
    sti r2, %-96, %-96
    sti r2, %-128, %-64
    fork %:arm_b
    ld %0, r16
    zjmp %:arm_a
arm_b:
    live %3
    sti r2, %224, %-64
    sti r2, %-224, %64
    ld %0, r16
    zjmp %:arm_b
