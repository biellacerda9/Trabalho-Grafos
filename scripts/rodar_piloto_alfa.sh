#!/usr/bin/env bash
set -euo pipefail

RAIZ_PROJETO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RAIZ_PROJETO"

ITERACOES="${ITERACOES:-30}"
BASE_SEMENTE="${BASE_SEMENTE:-$(date +%s)}"
MAX_SEMENTE=4294967295
alfas=(0.1 0.2 0.3 0.5)
instancias=(
    "instancias/Existing_Instances/V0030_d10.txt"
    "instancias/Existing_Instances/V0050_d30.txt"
    "instancias/Existing_Instances/V0070_d50.txt"
    "instancias/Existing_Instances/V0100_d70.txt"
    "instancias/Existing_Instances/V0200_d20.txt"
)
CSV_PILOTO="${CSV_PILOTO:-resultados_piloto_alfa_$(date +%Y%m%d_%H%M%S).csv}"

if [[ ! "$ITERACOES" =~ ^[0-9]+$ ]] || (( ITERACOES < 30 )); then
    echo "ITERACOES deve ser um inteiro maior ou igual a 30." >&2
    exit 1
fi

if [[ ! "$BASE_SEMENTE" =~ ^[0-9]+$ ]] || [[ "${#BASE_SEMENTE}" -gt 10 ]]; then
    echo "BASE_SEMENTE deve estar entre 0 e $MAX_SEMENTE." >&2
    exit 1
fi
BASE_SEMENTE=$((10#$BASE_SEMENTE))
if (( BASE_SEMENTE > MAX_SEMENTE )); then
    echo "BASE_SEMENTE deve estar entre 0 e $MAX_SEMENTE." >&2
    exit 1
fi

for instancia in "${instancias[@]}"; do
    if [[ ! -f "$instancia" ]]; then
        echo "Instancia do piloto nao encontrada: $instancia" >&2
        exit 1
    fi
done

make

saida_temporaria="$(mktemp)"
trap 'rm -f "$saida_temporaria"' EXIT

contador_sementes=0
proxima_semente() {
    SEMENTE_ATUAL=$(((BASE_SEMENTE + contador_sementes) % (MAX_SEMENTE + 1)))
    contador_sementes=$((contador_sementes + 1))
}

executar() {
    if ! ./mlst "$@" >"$saida_temporaria" 2>&1; then
        cat "$saida_temporaria" >&2
        return 1
    fi
}

total="$((${#instancias[@]} * ${#alfas[@]} * 10))"
execucao=0
echo "Piloto: ${#instancias[@]} instancias | alfas ${alfas[*]} | 10 repeticoes | $ITERACOES iteracoes"
echo "CSV: $CSV_PILOTO | semente inicial: $BASE_SEMENTE"

for instancia in "${instancias[@]}"; do
    for alfa in "${alfas[@]}"; do
        for repeticao in {1..10}; do
            execucao=$((execucao + 1))
            proxima_semente
            echo "[$execucao/$total] $instancia | alfa $alfa | repeticao $repeticao | semente $SEMENTE_ATUAL"
            executar "$instancia" randomizado --alfa "$alfa" \
                --iteracoes "$ITERACOES" --semente "$SEMENTE_ATUAL" \
                --csv "$CSV_PILOTO"
        done
    done
done

echo "Piloto concluido. Para comparar os alfas:"
echo "python3 scripts/resumir_piloto_alfa.py \"$CSV_PILOTO\""
