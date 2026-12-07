#!/usr/bin/env python3
"""Resume o piloto e compara os alfas pela qualidade media por instancia."""

import csv
import sys
from collections import defaultdict
from pathlib import Path


def main() -> int:
    if len(sys.argv) != 2:
        print("Uso: python3 scripts/resumir_piloto_alfa.py arquivo_piloto.csv", file=sys.stderr)
        return 2

    caminho = Path(sys.argv[1])
    if not caminho.is_file():
        print(f"CSV nao encontrado: {caminho}", file=sys.stderr)
        return 1

    dados = defaultdict(lambda: defaultdict(list))
    with caminho.open(newline="", encoding="utf-8-sig") as arquivo:
        leitor = csv.DictReader(arquivo)
        colunas = set(leitor.fieldnames or [])
        obrigatorias = {
            "instancia", "algoritmo", "alfa", "tempo_segundos",
            "melhor_valor", "media_folhas",
        }
        faltantes = obrigatorias - colunas
        if faltantes:
            print("Colunas ausentes no CSV: " + ", ".join(sorted(faltantes)), file=sys.stderr)
            return 1

        for linha in leitor:
            if linha["algoritmo"] != "randomizado" or not linha["alfa"]:
                continue
            alfa = format(float(linha["alfa"]), ".10g")
            instancia = linha["instancia"]
            dados[alfa][instancia].append(
                (
                    float(linha["melhor_valor"]),
                    float(linha["media_folhas"]),
                    float(linha["tempo_segundos"]),
                )
            )

    if not dados:
        print("O CSV nao contem execucoes do algoritmo randomizado com alfa.", file=sys.stderr)
        return 1

    instancias = sorted({instancia for por_instancia in dados.values() for instancia in por_instancia})
    medias_melhor = {
        alfa: {
            instancia: sum(item[0] for item in execucoes) / len(execucoes)
            for instancia, execucoes in por_instancia.items()
        }
        for alfa, por_instancia in dados.items()
    }

    # Cada instancia tem o mesmo peso, mesmo que seus valores de folhas difiram.
    gaps = defaultdict(list)
    for instancia in instancias:
        alfas_disponiveis = [alfa for alfa in dados if instancia in medias_melhor[alfa]]
        melhor_da_instancia = max(medias_melhor[alfa][instancia] for alfa in alfas_disponiveis)
        for alfa in alfas_disponiveis:
            media = medias_melhor[alfa][instancia]
            gap = 0.0 if melhor_da_instancia == 0 else (melhor_da_instancia - media) / melhor_da_instancia
            gaps[alfa].append(gap)

    linhas = []
    for alfa, por_instancia in dados.items():
        execucoes = [item for grupo in por_instancia.values() for item in grupo]
        linhas.append(
            (
                sum(gaps[alfa]) / len(gaps[alfa]),
                alfa,
                sum(medias_melhor[alfa].values()) / len(medias_melhor[alfa]),
                sum(item[1] for item in execucoes) / len(execucoes),
                sum(item[2] for item in execucoes) / len(execucoes),
                len(execucoes),
            )
        )

    linhas.sort()
    print("alfa | gap medio vs melhor alfa do piloto | media dos melhores | media das iteracoes | tempo medio (s) | execucoes")
    for gap, alfa, media_melhor, media_iteracoes, tempo, quantidade in linhas:
        print(
            f"{alfa} | {gap * 100:.2f}% | {media_melhor:.3f} | "
            f"{media_iteracoes:.3f} | {tempo:.6f} | {quantidade}"
        )

    selecionados = [linha[1] for linha in linhas[:3]]
    print("Tres alfas sugeridos pelo gap medio: " + ", ".join(selecionados))
    print("Considere tambem o tempo medio antes de fechar a escolha final.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
