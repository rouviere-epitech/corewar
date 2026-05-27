# Visual champions

These champions are generated directly as `.cor` files for the ncurses
visualizer. They are made to look good: many hot writes, mirrored attacks,
forked processes, and colorful memory zones.

Generate them again with:

```sh
python3 visual_champions/generate_visual_champions.py
```

Recommended full show:

```sh
./corewar -visu \
    visual_champions/01_neon_sweeper.cor \
    visual_champions/02_pulse_cannon.cor \
    visual_champions/03_spiral_dancer.cor \
    visual_champions/04_fork_bloom.cor \
    visual_champions/05_static_storm.cor \
    visual_champions/06_mirror_bite.cor
```

If you run only one or two of them, keep their expected player numbers with
`-n`, because each champion uses `live %N` to stay alive.

Example duo:

```sh
./corewar -visu \
    -n 1 visual_champions/01_neon_sweeper.cor \
    -n 2 visual_champions/02_pulse_cannon.cor
```
