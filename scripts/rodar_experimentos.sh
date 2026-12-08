#!/usr/bin/env bash
set -euo pipefail

RAIZ_PROJETO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$RAIZ_PROJETO"

ALFAS_TEXTO="${ALFAS:-0.1 0.2 0.3}"
ITERACOES="${ITERACOES:-30}"
ITERACOES_REATIVO="${ITERACOES_REATIVO:-300}"
BLOCO="${BLOCO:-30}"
BASE_SEMENTE="${BASE_SEMENTE:-$(date +%s)}"
MAX_SEMENTE=4294967295

read -r -a alfas <<< "$ALFAS_TEXTO"
if [[ "${#alfas[@]}" -ne 3 ]]; then
    echo "Informe exatamente tres valores de alfa em ALFAS." >&2
    exit 1
fi

for alfa in "${alfas[@]}"; do
    if [[ ! "$alfa" =~ ^[0-9]+([.][0-9]+)?$ ]] ||
       ! awk -v valor="$alfa" 'BEGIN { exit !(valor >= 0 && valor <= 1) }'; then
        echo "Valor de alfa invalido: $alfa (use valores entre 0 e 1)." >&2
        exit 1
    fi
done

if [[ ! "$ITERACOES" =~ ^[0-9]+$ ]] || (( ITERACOES < 30 )); then
    echo "ITERACOES deve ser um inteiro maior ou igual a 30." >&2
    exit 1
fi

if [[ ! "$ITERACOES_REATIVO" =~ ^[0-9]+$ ]] || (( ITERACOES_REATIVO < 300 )); then
    echo "ITERACOES_REATIVO deve ser um inteiro maior ou igual a 300." >&2
    exit 1
fi
if [[ ! "$BLOCO" =~ ^[0-9]+$ ]] || (( BLOCO < 30 || BLOCO > 50 )); then
    echo "BLOCO deve estar entre 30 e 50." >&2
    exit 1
fi
lista_alfas="$(IFS=,; echo "${alfas[*]}")"   # "0.1 0.2 0.3" vira "0.1,0.2,0.3"

if [[ ! "$BASE_SEMENTE" =~ ^[0-9]+$ ]] || [[ "${#BASE_SEMENTE}" -gt 10 ]]; then
    echo "BASE_SEMENTE deve estar entre 0 e $MAX_SEMENTE." >&2
    exit 1
fi
BASE_SEMENTE=$((10#$BASE_SEMENTE))
if (( BASE_SEMENTE > MAX_SEMENTE )); then
    echo "BASE_SEMENTE deve estar entre 0 e $MAX_SEMENTE." >&2
    exit 1
fi

instancias=()
if [[ "$#" -gt 0 ]]; then
    for instancia in "$@"; do
        if [[ ! -f "$instancia" ]]; then
            echo "Instancia nao encontrada: $instancia" >&2
            exit 1
        fi
        instancias+=("$instancia")
    done
else
    mapfile -d '' instancias < <(
        find instancias -mindepth 2 -type f -name '*.txt' \
            ! -path 'instancias/Pequenas/*' -print0 | sort -z
    )
fi

if [[ "${#instancias[@]}" -eq 0 ]]; then
    echo "Nenhuma instancia de benchmark encontrada." >&2
    exit 1
fi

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

total="$((${#instancias[@]} * 10 * (2 + ${#alfas[@]})))"
execucao=0
echo "Instancias: ${#instancias[@]} | execucoes planejadas: $total"
echo "Alfas: ${alfas[*]} | iteracoes randomizadas: $ITERACOES | semente inicial: $BASE_SEMENTE"

for instancia in "${instancias[@]}"; do
    for repeticao in {1..10}; do
        execucao=$((execucao + 1))
        proxima_semente
        echo "[$execucao/$total] guloso | $instancia | repeticao $repeticao | semente $SEMENTE_ATUAL"
        executar "$instancia" guloso --semente "$SEMENTE_ATUAL"

        for alfa in "${alfas[@]}"; do
            execucao=$((execucao + 1))
            proxima_semente
            echo "[$execucao/$total] randomizado | $instancia | alfa $alfa | repeticao $repeticao | semente $SEMENTE_ATUAL"
            executar "$instancia" randomizado --alfa "$alfa" \
                --iteracoes "$ITERACOES" --semente "$SEMENTE_ATUAL"
        done

        execucao=$((execucao + 1))
        proxima_semente
        echo "[$execucao/$total] reativo | $instancia | alfas $lista_alfas | repeticao $repeticao | semente $SEMENTE_ATUAL"
        executar "$instancia" reativo --alfas "$lista_alfas" \
            --iteracoes "$ITERACOES_REATIVO" --bloco "$BLOCO" --semente "$SEMENTE_ATUAL"
    done
done

echo "Experimentos concluidos. Resultados em resultados.csv"
