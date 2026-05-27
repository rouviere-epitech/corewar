#!/usr/bin/env python3
"""Generate aggressive Corewar champions tuned for this VM."""

from pathlib import Path
from struct import pack


MAGIC = 0x00EA83F3
NAME_SIZE = 129
COMMENT_SIZE = 2049
ROOT = Path(__file__).resolve().parent

REG = "reg"
DIR = "dir"
IND = "ind"
DATA = "data"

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
    "ldi": {"code": 0x0A, "coding": True, "indexed": True},
    "sti": {"code": 0x0B, "coding": True, "indexed": True},
    "fork": {"code": 0x0C, "coding": False, "indexed": True},
    "lld": {"code": 0x0D, "coding": True, "indexed": False},
    "lldi": {"code": 0x0E, "coding": True, "indexed": True},
    "lfork": {"code": 0x0F, "coding": False, "indexed": True},
}

TYPE_CODE = {
    REG: 0b01,
    DIR: 0b10,
    IND: 0b11,
}


def reg(number):
    return (REG, number, False, 0)


def direct(value, relative=False, add=0):
    return (DIR, value, relative, add)


def indirect(value):
    return (IND, value, False, 0)


def label(name, add=0):
    return direct(name, True, add)


def ind_label(name, add=0):
    return (IND, name, True, add)


def signed(value, bits):
    limit = 1 << bits
    mask = limit - 1
    value &= mask
    if value & (1 << (bits - 1)):
        value -= limit
    return value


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

    def data(self, content):
        self.items.append((DATA, bytes(content)))

    def zeros(self, size):
        self.data(bytes(size))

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
            if item[0] == "inst":
                pc += self.size_of_inst(item[1], item[2])
            if item[0] == DATA:
                pc += len(item[1])
        return labels

    def coding_byte(self, args):
        value = 0

        for index, arg in enumerate(args):
            value |= TYPE_CODE[arg[0]] << (6 - index * 2)
        return value

    def arg_value(self, arg, pc, labels):
        value = arg[1]

        if arg[2] is True:
            return labels[value] + arg[3] - pc
        return value + arg[3]

    def emit_arg(self, op, arg, pc, labels):
        size = self.size_of_arg(op, arg)
        value = self.arg_value(arg, pc, labels)

        if arg[0] == REG:
            return pack(">B", value & 0xFF)
        if size == 2:
            return pack(">h", signed(value, 16))
        return pack(">i", signed(value, 32))

    def body(self):
        labels = self.labels()
        pc = 0
        output = bytearray()

        for item in self.items:
            if item[0] == "label":
                continue
            if item[0] == DATA:
                output.extend(item[1])
                pc += len(item[1])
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

    def render_arg(self, arg):
        if arg[0] == REG:
            return f"r{arg[1]}"
        if arg[0] == DIR:
            if arg[2]:
                return f"%:{arg[1]}{self.render_add(arg[3])}"
            return f"%{self.render_number(arg[1] + arg[3], 32)}"
        if arg[2]:
            return f":{arg[1]}{self.render_add(arg[3])}"
        return str(self.render_number(arg[1] + arg[3], 16))

    @staticmethod
    def render_add(value):
        if value == 0:
            return ""
        if value > 0:
            return f"+{value}"
        return str(value)

    @staticmethod
    def render_number(value, bits):
        if value > (1 << (bits - 1)) - 1:
            return signed(value, bits)
        return value

    def source(self):
        lines = [
            f'.name "{self.name}"',
            f'.comment "{self.comment}"',
            "",
            "# Pseudo-source: generated directly as .cor.",
            f"# Expected player number: {self.player_number}.",
            "",
        ]

        for item in self.items:
            if item[0] == "label":
                lines.append(f"{item[1]}:")
            if item[0] == "inst":
                rendered = ", ".join(self.render_arg(arg) for arg in item[2])
                lines.append(f"    {item[1]} {rendered}")
            if item[0] == DATA:
                lines.append(f"    # {len(item[1])} bytes reserved for boot code")
        return "\n".join(lines) + "\n"

    def write(self):
        body = self.body()

        if len(body) > 1024:
            raise ValueError(f"{self.filename} is too big: {len(body)} bytes")
        (ROOT / f"{self.filename}.s").write_text(self.source())
        (ROOT / f"{self.filename}.cor").write_bytes(self.header(body) + body)
        print(f"{self.filename}.cor: {len(body)} bytes")


def live(champ):
    champ.inst("live", direct(champ.player_number))


def set_carry(champ):
    champ.inst("ld", direct(0), reg(16))


def jump(champ, target):
    champ.inst("zjmp", label(target))


def storm_lives(champ):
    for number in range(1, 7):
        champ.inst("live", direct(number))
    live(champ)


def load_seed_words(champ):
    champ.inst("ld", direct(0x02900000), reg(2))
    champ.inst("ld", direct(0x00001001), reg(3))
    champ.inst("ld", direct(champ.player_number), reg(4))
    champ.inst("ld", direct(0x0CFFFB09), reg(5))
    champ.inst("ld", direct(0xFFF80000), reg(7))
    champ.inst("ld", direct(0), reg(6))


def install_seed(champ, name):
    champ.inst("st", reg(2), ind_label(name, 0))
    champ.inst("st", reg(3), ind_label(name, 4))
    champ.inst("st", reg(4), ind_label(name, 8))
    champ.inst("st", reg(5), ind_label(name, 12))
    champ.inst("st", reg(7), ind_label(name, 16))
    champ.inst("fork", label(name))


def lay_bombs(champ, offsets):
    for offset in offsets:
        champ.inst("st", reg(6), indirect(offset))


def wide_bombs(champ, pairs):
    for left, right in pairs:
        champ.inst("sti", reg(6), direct(left), direct(right))


def reserve_seeds(champ, names):
    for name in names:
        champ.mark(name)
        champ.zeros(20)


def hydra(filename, name, number, seed_names, bomb_offsets, wide_pairs, comment):
    champ = Champion(filename, name, number, comment)

    live(champ)
    set_carry(champ)
    load_seed_words(champ)
    for seed in seed_names:
        live(champ)
        install_seed(champ, seed)
    champ.mark("storm")
    storm_lives(champ)
    lay_bombs(champ, bomb_offsets)
    wide_bombs(champ, wide_pairs)
    jump(champ, "storm")
    reserve_seeds(champ, seed_names)
    return champ


def make_champions():
    return [
        hydra(
            "01_omega_hydra",
            "Omega Hydra",
            1,
            ["seed_a", "seed_b", "seed_c", "seed_d", "seed_e", "seed_f"],
            [476, 452, 428, 404, -476, -452, -428, -404],
            [(300, 152), (-300, -152), (248, 120), (-248, -120)],
            "Live-flood hydra: multiplies, survives, and zero-bombs lanes.",
        ),
        hydra(
            "02_cycle_plague",
            "Cycle Plague",
            2,
            ["plague_a", "plague_b", "plague_c", "plague_d", "plague_e"],
            [508, 492, 460, 444, 380, -508, -492, -460, -444, -380],
            [(256, 255), (-256, -255), (192, 191), (-192, -191)],
            "Forces cycle_to_die down while spreading live-loop drones.",
        ),
        hydra(
            "03_null_reaper",
            "Null Reaper",
            3,
            ["reap_a", "reap_b", "reap_c", "reap_d", "reap_e"],
            [360, 388, 416, 444, 472, -360, -388, -416, -444, -472],
            [(200, 200), (-200, -200), (255, 1), (-255, -1)],
            "Aggressive core-clearer with many synchronized live drones.",
        ),
        hydra(
            "04_redline_tyrant",
            "Redline Tyrant",
            4,
            ["tyrant_a", "tyrant_b", "tyrant_c", "tyrant_d", "tyrant_e"],
            [336, 368, 400, 432, 464, 496, -336, -368, -400, -432],
            [(310, 130), (-310, -130), (170, 170), (-170, -170)],
            "Pressure fighter: fast live storm, traps, and process flooding.",
        ),
        hydra(
            "99_final_boss",
            "Final Boss 99",
            99,
            [
                "boss_a",
                "boss_b",
                "boss_c",
                "boss_d",
                "boss_e",
                "boss_f",
                "boss_g",
                "boss_h",
            ],
            [
                508,
                484,
                460,
                436,
                412,
                388,
                -508,
                -484,
                -460,
                -436,
                -412,
                -388,
            ],
            [(320, 180), (-320, -180), (255, 244), (-255, -244)],
            "Boss mode: run with -n 99 to live last and flood the arena.",
        ),
    ]


def main():
    for champion in make_champions():
        champion.write()


if __name__ == "__main__":
    main()
