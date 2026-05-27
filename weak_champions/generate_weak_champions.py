#!/usr/bin/env python3
"""Generate intentionally weak/funny Corewar champions."""

from pathlib import Path
from struct import pack


MAGIC = 0x00EA83F3
NAME_SIZE = 129
COMMENT_SIZE = 2049
ROOT = Path(__file__).resolve().parent


def header(name, comment, body):
    name_bytes = name.encode()[: NAME_SIZE - 1].ljust(NAME_SIZE, b"\0")
    comment_bytes = comment.encode()[: COMMENT_SIZE - 1]
    comment_bytes = comment_bytes.ljust(COMMENT_SIZE, b"\0")
    return (
        pack(">I", MAGIC)
        + name_bytes
        + b"\0" * 3
        + pack(">I", len(body))
        + comment_bytes
        + b"\0" * 3
    )


def live(number):
    return b"\x01" + pack(">i", number)


def ld_dir_reg(value, reg):
    return b"\x02\x90" + pack(">i", value) + pack(">B", reg)


def st_reg_ind(reg, offset):
    return b"\x03\x70" + pack(">B", reg) + pack(">h", offset)


def zjmp(offset):
    return b"\x09" + pack(">h", offset)


def aff(reg):
    return b"\x10\x40" + pack(">B", reg)


def blank_potato():
    return bytes(24)


def live_snail(number):
    return live(number) + ld_dir_reg(0, 16) + zjmp(-12)


def tiny_poke(number):
    return live(number) + st_reg_ind(1, 32) + ld_dir_reg(0, 16) + zjmp(-17)


def slow_painter(number):
    return (
        ld_dir_reg(0x0BADF00D, 2)
        + ld_dir_reg(0, 16)
        + live(number)
        + st_reg_ind(2, 180)
        + st_reg_ind(2, -180)
        + zjmp(-15)
    )


def confused_radio(number):
    return aff(1) + live(number) + ld_dir_reg(0, 16) + zjmp(-15)


def lazy_wall(number):
    return (
        ld_dir_reg(0, 2)
        + live(number)
        + st_reg_ind(2, 64)
        + st_reg_ind(2, -64)
        + zjmp(-15)
    )


CHAMPIONS = [
    (
        "01_blank_potato",
        "Blank Potato",
        1,
        "Does almost nothing and dies with dignity.",
        blank_potato(),
        ["# Empty invalid memory. This champion is intentionally useless."],
    ),
    (
        "02_live_snail",
        "Live Snail",
        2,
        "Only says live forever, very slowly.",
        live_snail(2),
        ["loop:", "    live %2", "    ld %0, r16", "    zjmp %:loop"],
    ),
    (
        "03_tiny_poke",
        "Tiny Poke",
        3,
        "A tiny poke, then back to hiding.",
        tiny_poke(3),
        ["loop:", "    live %3", "    st r1, 32", "    ld %0, r16", "    zjmp %:loop"],
    ),
    (
        "04_slow_painter",
        "Slow Painter",
        4,
        "Paints two far bytes and hopes nobody notices.",
        slow_painter(4),
        [
            "    ld %195948557, r2",
            "    ld %0, r16",
            "loop:",
            "    live %4",
            "    st r2, 180",
            "    st r2, -180",
            "    zjmp %:loop",
        ],
    ),
    (
        "05_confused_radio",
        "Confused Radio",
        5,
        "Mostly makes noise, sometimes remembers to live.",
        confused_radio(5),
        ["loop:", "    aff r1", "    live %5", "    ld %0, r16", "    zjmp %:loop"],
    ),
    (
        "06_lazy_wall",
        "Lazy Wall",
        6,
        "Builds a tiny zero wall around itself.",
        lazy_wall(6),
        [
            "    ld %0, r2",
            "loop:",
            "    live %6",
            "    st r2, 64",
            "    st r2, -64",
            "    zjmp %:loop",
        ],
    ),
]


def source(name, comment, number, lines):
    return "\n".join(
        [
            f'.name "{name}"',
            f'.comment "{comment}"',
            "",
            "# Pseudo-source: generated directly as .cor.",
            f"# Expected player number: {number}.",
            "",
            *lines,
            "",
        ]
    )


def main():
    for filename, name, number, comment, body, lines in CHAMPIONS:
        (ROOT / f"{filename}.cor").write_bytes(header(name, comment, body) + body)
        (ROOT / f"{filename}.s").write_text(source(name, comment, number, lines))
        print(f"{filename}.cor: {len(body)} bytes")


if __name__ == "__main__":
    main()
