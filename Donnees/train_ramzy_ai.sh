#!/bin/sh
# Reconstitue les poids de RAMZY IA depuis les exemples supervises, sans reseau.
set -eu
cd "$(dirname "$0")"
python3 generate_ai_corpus.py
python3 generate_ai_curriculum.py
python3 generate_ai_cues.py
gcc -O2 -DGUI_BUILD -Wno-unused-function -Wno-unused-variable -o ramzy_ai_trainer ramzy.c -lm
./ramzy_ai_trainer -75
rm -f ramzy_ai_trainer
printf 'RAMZY IA : modele local entraine et sauvegarde.\n'
