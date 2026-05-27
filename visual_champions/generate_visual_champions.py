#!/usr/bin/env python3
"""Generate visual Corewar champions for the ncurses bonus."""

from pathlib import Path
from struct import pack


MAGIC = 0x00EA83F3
NAME_SIZE = 129
COMMENT_SIZE = 2049
ROOT = Path(__file__).resolve().parent

REG = "reg"
DIR = "dir"
IND = "ind"

OPS = {
    "live": {"code": 0x01, "coding": False, "indexed": False},
    "ld": {"code": 0x02, "coding": True, "indexed": False},
    "st": {"code": 0x03, "coding": True, "indexed": False},
    "add": {"code": 0x04, "coding": True, "indexed": False},
    "sub": {"code": 0x05, "coding": True, "indexed": False},
    "and": {"code": 0x06, "coding": True, "indexed": False},
    "or": {"code": 0x07, "coding": True, "indexed": False},
    "xor": {"code": 0x08, "coding": True, "indexed": False},
    "zjmp": {"code": 0x09, "coding": False, "indexed": True},
    "sti": {"code": 0x0B, "coding": True, "indexed": True},
    "fork": {"code": 0x0C, "coding": False, "indexed": True},
    "lfork": {"code": 0x0F, "coding": False, "indexed": True},
}

TYPE_CODE = {
    REG: 0b01,
    DIR: 0b10,
    IND: 0b11,
}


def reg(number):
    return (REG, number)


def direct(value, relative=False):
    return (DIR, value, relative)


def indirect(value):
    return (IND, value)


def label(name):
    return (DIR, name, True)


class Champion:
    def __init__(self, filename, name, player_number, comment):
        self.filename = filename
        self.name = name
        self.player_number = player_number
        self.comment = comment
        self.items = []

    def mark(self, name):
        self.items.append(("label", name))

    def inst(self, op, *args):
        self.items.append(("inst", op, args))

    def size_of_arg(self, op, arg):
        if arg[0] == REG:
            return 1
        if arg[0] == IND:
            return 2
        return 2 if OPS[op]["indexed"] else 4

    def size_of_inst(self, op, args):
        size = 1
        if OPS[op]["coding"]:
            size += 1
        for arg in args:
            size += self.size_of_arg(op, arg)
        return size

    def labels(self):
        labels = {}
        pc = 0

        for item in self.items:
            if item[0] == "label":
                labels[item[1]] = pc
            else:
                pc += self.size_of_inst(item[1], item[2])
        return labels

    def coding_byte(self, args):
        value = 0

        for index, arg in enumerate(args):
            value |= TYPE_CODE[arg[0]] << (6 - index * 2)
        return value

    def arg_value(self, arg, pc, labels):
        value = arg[1]

        if len(arg) >= 3 and arg[2] is True and isinstance(value, str):
            return labels[value] - pc
        return value

    def emit_arg(self, op, arg, pc, labels):
        size = self.size_of_arg(op, arg)
        value = self.arg_value(arg, pc, labels)

        if arg[0] == REG:
            return pack(">B", value & 0xFF)
        if size == 2:
            return pack(">h", value)
        return pack(">i", value)

    def body(self):
        labels = self.labels()
        pc = 0
        output = bytearray()

        for item in self.items:
            if item[0] == "label":
                continue
            op = item[1]
            args = item[2]
            output.append(OPS[op]["code"])
            if OPS[op]["coding"]:
                output.append(self.coding_byte(args))
            for arg in args:
                output.extend(self.emit_arg(op, arg, pc, labels))
            pc += self.size_of_inst(op, args)
        return bytes(output)

    def header(self, body):
        name = self.name.encode()[: NAME_SIZE - 1].ljust(NAME_SIZE, b"\0")
        comment = self.comment.encode()[: COMMENT_SIZE - 1]
        comment = comment.ljust(COMMENT_SIZE, b"\0")

        return (
            pack(">I", MAGIC)
            + name
            + b"\0" * 3
            + pack(">I", len(body))
            + comment
            + b"\0" * 3
        )

    def source(self):
        lines = [
            f'.name "{self.name}"',
            f'.comment "{self.comment}"',
            "",
            "# Pseudo-source: these files are generated directly as .cor.",
            f"# Run with player number {self.player_number}.",
            "",
        ]

        for item in self.items:
            if item[0] == "label":
                lines.append(f"{item[1]}:")
                continue
            op = item[1]
            rendered = []
            for arg in item[2]:
                if arg[0] == REG:
                    rendered.append(f"r{arg[1]}")
                if arg[0] == DIR:
                    prefix = "%:" if len(arg) >= 3 and arg[2] else "%"
                    rendered.append(f"{prefix}{arg[1]}")
                if arg[0] == IND:
                    rendered.append(str(arg[1]))
            lines.append(f"    {op} {', '.join(rendered)}")
        return "\n".join(lines) + "\n"

    def write(self):
        body = self.body()

        (ROOT / f"{self.filename}.s").write_text(self.source())
        (ROOT / f"{self.filename}.cor").write_bytes(self.header(body) + body)
        print(f"{self.filename}.cor: {len(body)} bytes")


def live(champ):
    champ.inst("live", direct(champ.player_number))


def keep_loop(champ, target):
    champ.inst("ld", direct(0), reg(16))
    champ.inst("zjmp", label(target))


def neon_sweeper():
    champ = Champion(
        "01_neon_sweeper",
        "Neon Sweeper",
        1,
        "Fast green scanner: forks and paints hot rails around itself.",
    )
    live(champ)
    champ.inst("ld", direct(0x11FF11FF), reg(2))
    champ.inst("ld", direct(0x00010001), reg(3))
    champ.inst("ld", direct(0), reg(16))
    champ.mark("loop")
    live(champ)
    champ.inst("st", reg(2), indirect(220))
    champ.inst("st", reg(2), indirect(244))
    champ.inst("st", reg(2), indirect(268))
    champ.inst("add", reg(2), reg(3), reg(2))
    champ.inst("st", reg(2), indirect(292))
    champ.inst("fork", label("drone_a"))
    keep_loop(champ, "loop")
    champ.mark("drone_a")
    live(champ)
    champ.inst("st", reg(2), indirect(-220))
    champ.inst("st", reg(2), indirect(-244))
    champ.inst("st", reg(2), indirect(-268))
    champ.inst("fork", label("drone_b"))
    keep_loop(champ, "drone_a")
    champ.mark("drone_b")
    live(champ)
    champ.inst("sti", reg(2), direct(160), direct(64))
    champ.inst("sti", reg(2), direct(176), direct(80))
    keep_loop(champ, "drone_b")
    return champ


def pulse_cannon():
    champ = Champion(
        "02_pulse_cannon",
        "Pulse Cannon",
        2,
        "Magenta artillery: mirrored shots at the IDX_MOD edge.",
    )
    live(champ)
    champ.inst("ld", direct(0x7F0033CC), reg(2))
    champ.inst("ld", direct(0x00100010), reg(3))
    champ.inst("ld", direct(0), reg(16))
    champ.mark("loop")
    live(champ)
    champ.inst("st", reg(2), indirect(480))
    champ.inst("st", reg(2), indirect(464))
    champ.inst("st", reg(2), indirect(448))
    champ.inst("xor", reg(2), reg(3), reg(2))
    champ.inst("st", reg(2), indirect(-480))
    champ.inst("fork", label("left_battery"))
    keep_loop(champ, "loop")
    champ.mark("left_battery")
    live(champ)
    champ.inst("sti", reg(2), direct(-256), direct(-128))
    champ.inst("sti", reg(2), direct(-272), direct(-112))
    champ.inst("fork", label("right_battery"))
    keep_loop(champ, "left_battery")
    champ.mark("right_battery")
    live(champ)
    champ.inst("sti", reg(2), direct(256), direct(128))
    champ.inst("sti", reg(2), direct(272), direct(112))
    keep_loop(champ, "right_battery")
    return champ


def spiral_dancer():
    champ = Champion(
        "03_spiral_dancer",
        "Spiral Dancer",
        3,
        "Golden spiral: writes diagonal-looking trails via STI sums.",
    )
    live(champ)
    champ.inst("ld", direct(0x00FFAA55), reg(2))
    champ.inst("ld", direct(0x00030003), reg(3))
    champ.inst("ld", direct(0), reg(16))
    champ.mark("loop")
    live(champ)
    champ.inst("sti", reg(2), direct(96), direct(96))
    champ.inst("sti", reg(2), direct(128), direct(64))
    champ.inst("sti", reg(2), direct(160), direct(32))
    champ.inst("add", reg(2), reg(3), reg(2))
    champ.inst("fork", label("arm_a"))
    keep_loop(champ, "loop")
    champ.mark("arm_a")
    live(champ)
    champ.inst("sti", reg(2), direct(-96), direct(-96))
    champ.inst("sti", reg(2), direct(-128), direct(-64))
    champ.inst("fork", label("arm_b"))
    keep_loop(champ, "arm_a")
    champ.mark("arm_b")
    live(champ)
    champ.inst("sti", reg(2), direct(224), direct(-64))
    champ.inst("sti", reg(2), direct(-224), direct(64))
    keep_loop(champ, "arm_b")
    return champ


def fork_bloom():
    champ = Champion(
        "04_fork_bloom",
        "Fork Bloom",
        4,
        "Blue flower: several petals fork and pulse around the core.",
    )
    live(champ)
    champ.inst("ld", direct(0x55AA55AA), reg(2))
    champ.inst("ld", direct(0), reg(16))
    champ.mark("loop")
    live(champ)
    champ.inst("st", reg(2), indirect(200))
    champ.inst("st", reg(2), indirect(-200))
    champ.inst("fork", label("petal_one"))
    keep_loop(champ, "loop")
    champ.mark("petal_one")
    live(champ)
    champ.inst("st", reg(2), indirect(300))
    champ.inst("st", reg(2), indirect(320))
    champ.inst("fork", label("petal_two"))
    keep_loop(champ, "petal_one")
    champ.mark("petal_two")
    live(champ)
    champ.inst("st", reg(2), indirect(-300))
    champ.inst("st", reg(2), indirect(-320))
    champ.inst("fork", label("petal_three"))
    keep_loop(champ, "petal_two")
    champ.mark("petal_three")
    live(champ)
    champ.inst("st", reg(2), indirect(420))
    champ.inst("st", reg(2), indirect(-420))
    keep_loop(champ, "petal_three")
    return champ


def static_storm():
    champ = Champion(
        "05_static_storm",
        "Static Storm",
        5,
        "Cyan noise field: mutates registers and sprays mirrored static.",
    )
    live(champ)
    champ.inst("ld", direct(0x2EADBEEF), reg(2))
    champ.inst("ld", direct(0x01020408), reg(3))
    champ.inst("ld", direct(0x0F0F0F0F), reg(4))
    champ.inst("ld", direct(0), reg(16))
    champ.mark("loop")
    live(champ)
    champ.inst("xor", reg(2), reg(3), reg(2))
    champ.inst("or", reg(2), reg(4), reg(5))
    champ.inst("st", reg(5), indirect(180))
    champ.inst("st", reg(2), indirect(360))
    champ.inst("st", reg(5), indirect(-360))
    champ.inst("add", reg(3), reg(4), reg(3))
    keep_loop(champ, "loop")
    return champ


def mirror_bite():
    champ = Champion(
        "06_mirror_bite",
        "Mirror Bite",
        6,
        "Red mirror jaws: bites forward and backward with changing teeth.",
    )
    live(champ)
    champ.inst("ld", direct(0x700DF00D), reg(2))
    champ.inst("ld", direct(0x11111111), reg(3))
    champ.inst("ld", direct(0), reg(16))
    champ.mark("loop")
    live(champ)
    champ.inst("st", reg(2), indirect(240))
    champ.inst("st", reg(2), indirect(-240))
    champ.inst("sub", reg(2), reg(3), reg(2))
    champ.inst("st", reg(2), indirect(408))
    champ.inst("st", reg(2), indirect(-408))
    champ.inst("fork", label("jaw"))
    keep_loop(champ, "loop")
    champ.mark("jaw")
    live(champ)
    champ.inst("sti", reg(2), direct(180), direct(-72))
    champ.inst("sti", reg(2), direct(-180), direct(72))
    keep_loop(champ, "jaw")
    return champ


def main():
    for champ in [
        neon_sweeper(),
        pulse_cannon(),
        spiral_dancer(),
        fork_bloom(),
        static_storm(),
        mirror_bite(),
    ]:
        champ.write()


if __name__ == "__main__":
    main()
