#!/bin/sh

set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$ROOT_DIR"

COREWAR=${COREWAR:-./corewar}

build_if_needed()
{
    if [ -x "$COREWAR" ]; then
        return
    fi
    echo "corewar introuvable, compilation..."
    make
}

generate_if_needed()
{
    if [ ! -f visual_champions/01_neon_sweeper.cor ]; then
        python3 visual_champions/generate_visual_champions.py
    fi
    if [ ! -f power_champions/99_final_boss.cor ]; then
        python3 power_champions/generate_power_champions.py
    fi
    if [ ! -f weak_champions/01_blank_potato.cor ]; then
        python3 weak_champions/generate_weak_champions.py
    fi
}

show_menu()
{
    cat <<'MENU'

================ COREWAR PACK LAUNCHER ================

Choisis un pack a lancer en mode -visu :

  1) Stylé CRT
     Les 6 champions visuels, beau rendu graphique.

  2) Power Pack
     Omega Hydra, Cycle Plague, Null Reaper, Redline Tyrant.

  3) Final Boss 99
     Les 6 champions stylés contre le boss en -n 99.

  4) Omega vs Visuals
     Omega Hydra contre 5 champions visuels.

  5) Pack Nuls
     Champions faibles/fun pour regarder mourir des patates.

  6) Boss Massacre
     Final Boss 99 contre le pack nul.

  7) Duel Sale
     Omega Hydra contre Final Boss 99.

  8) Chaos Total
     Mix nuls + stylés + forts + boss.

  9) Duel Stylé
     Neon Sweeper contre Pulse Cannon.

  q) Quitter

========================================================
MENU
}

launch()
{
    name=$1
    shift
    echo
    echo "Lancement du pack: $name"
    echo "Astuce: +/- vitesse, m map/hex, q quitter."
    echo
    sleep 1
    exec "$COREWAR" -visu "$@"
}

choose_pack()
{
    case "$1" in
        1)
            launch "Style CRT" \
                -n 1 visual_champions/01_neon_sweeper.cor \
                -n 2 visual_champions/02_pulse_cannon.cor \
                -n 3 visual_champions/03_spiral_dancer.cor \
                -n 4 visual_champions/04_fork_bloom.cor \
                -n 5 visual_champions/05_static_storm.cor \
                -n 6 visual_champions/06_mirror_bite.cor
            ;;
        2)
            launch "Power Pack" \
                -n 1 power_champions/01_omega_hydra.cor \
                -n 2 power_champions/02_cycle_plague.cor \
                -n 3 power_champions/03_null_reaper.cor \
                -n 4 power_champions/04_redline_tyrant.cor
            ;;
        3)
            launch "Final Boss 99" \
                -n 1 visual_champions/01_neon_sweeper.cor \
                -n 2 visual_champions/02_pulse_cannon.cor \
                -n 3 visual_champions/03_spiral_dancer.cor \
                -n 4 visual_champions/04_fork_bloom.cor \
                -n 5 visual_champions/05_static_storm.cor \
                -n 6 visual_champions/06_mirror_bite.cor \
                -n 99 power_champions/99_final_boss.cor
            ;;
        4)
            launch "Omega vs Visuals" \
                -n 1 power_champions/01_omega_hydra.cor \
                -n 2 visual_champions/02_pulse_cannon.cor \
                -n 3 visual_champions/03_spiral_dancer.cor \
                -n 4 visual_champions/04_fork_bloom.cor \
                -n 5 visual_champions/05_static_storm.cor \
                -n 6 visual_champions/06_mirror_bite.cor
            ;;
        5)
            launch "Pack Nuls" \
                -n 1 weak_champions/01_blank_potato.cor \
                -n 2 weak_champions/02_live_snail.cor \
                -n 3 weak_champions/03_tiny_poke.cor \
                -n 4 weak_champions/04_slow_painter.cor \
                -n 5 weak_champions/05_confused_radio.cor \
                -n 6 weak_champions/06_lazy_wall.cor
            ;;
        6)
            launch "Boss Massacre" \
                -n 1 weak_champions/01_blank_potato.cor \
                -n 2 weak_champions/02_live_snail.cor \
                -n 3 weak_champions/03_tiny_poke.cor \
                -n 4 weak_champions/04_slow_painter.cor \
                -n 5 weak_champions/05_confused_radio.cor \
                -n 6 weak_champions/06_lazy_wall.cor \
                -n 99 power_champions/99_final_boss.cor
            ;;
        7)
            launch "Duel Sale" \
                -n 1 power_champions/01_omega_hydra.cor \
                -n 99 power_champions/99_final_boss.cor
            ;;
        8)
            launch "Chaos Total" \
                -n 1 power_champions/01_omega_hydra.cor \
                -n 2 weak_champions/02_live_snail.cor \
                -n 3 visual_champions/03_spiral_dancer.cor \
                -n 4 power_champions/04_redline_tyrant.cor \
                -n 5 weak_champions/05_confused_radio.cor \
                -n 6 visual_champions/06_mirror_bite.cor \
                -n 99 power_champions/99_final_boss.cor
            ;;
        9)
            launch "Duel Style" \
                -n 1 visual_champions/01_neon_sweeper.cor \
                -n 2 visual_champions/02_pulse_cannon.cor
            ;;
        q|Q)
            echo "Annule."
            exit 0
            ;;
        *)
            echo "Choix invalide: $1"
            exit 84
            ;;
    esac
}

build_if_needed
generate_if_needed
show_menu

printf "Ton choix: "
read -r choice
choose_pack "$choice"
