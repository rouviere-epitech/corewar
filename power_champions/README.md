# Power champions

These champions are generated directly as `.cor` files. They are tuned for
this Corewar VM, with live flooding, planted live-loop drones, process
multiplication, and zero-bomb lanes.

Regenerate them with:

```sh
python3 power_champions/generate_power_champions.py
```

Strongest one-on-one pick:

```sh
./corewar -visu \
    -n 1 power_champions/01_omega_hydra.cor \
    -n 2 visual_champions/02_pulse_cannon.cor
```

Power demo against the visual pack:

```sh
./power_champions/run_power_vs_visual.sh
```

Power pack mirror match:

```sh
./power_champions/run_power_pack.sh
```

Most brutal demo:

```sh
./power_champions/run_final_boss.sh
```

Keep the `-n` values when launching these champions. Their `live` instructions
are intentionally bound to their expected player number.

`99_final_boss.cor` is meant to be launched with `-n 99`: this makes it execute
after ordinary numbered players, so it tends to claim the last live while its
fork drones flood the arena.
