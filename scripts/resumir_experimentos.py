#!/usr/bin/env python3
"""Gera tabelas agregadas a partir do CSV produzido por mlst."""

import argparse
import csv
import statistics
from collections import defaultdict
from pathlib import Path


def carregar_referencias(caminho):
    if caminho is None:
        return {}

    referencias = {}
    with open(caminho, newline="", encoding="utf-8-sig") as arquivo:
        leitor = csv.DictReader(arquivo)
        if not {"instancia", "otimo_referencia"}.issubset(leitor.fieldnames or []):
            raise ValueError("O CSV de referencias precisa das colunas instancia,otimo_referencia")
        for linha in leitor:
            nome = Path(linha["instancia"].strip()).stem
            valor = float(linha["otimo_referencia"])
            if valor <= 0:
                raise ValueError(f"Otimo de referencia deve ser positivo: {nome}")
            referencias[nome] = valor
    return referencias


def resumir(caminho_entrada, caminho_saida, caminho_referencias=None):
    grupos = defaultdict(lambda: {"melhores": [], "medias": [], "tempos": []})
    referencias = carregar_referencias(caminho_referencias)

    with open(caminho_entrada, newline="", encoding="utf-8-sig") as arquivo:
        leitor = csv.DictReader(arquivo)
        obrigatorias = {
            "instancia", "algoritmo", "alfa", "tempo_segundos",
            "melhor_valor", "media_folhas",
        }
        if not obrigatorias.issubset(leitor.fieldnames or []):
            raise ValueError("CSV de resultados sem as colunas esperadas pelo programa")
        for linha in leitor:
            nome = Path(linha["instancia"].strip()).stem
            algoritmo = linha["algoritmo"].strip()
            alfa = linha["alfa"].strip()
            chave = (nome, algoritmo, alfa)
            grupo = grupos[chave]
            grupo["melhores"].append(float(linha["melhor_valor"]))
            grupo["medias"].append(float(linha["media_folhas"]))
            grupo["tempos"].append(float(linha["tempo_segundos"]))

    colunas = [
        "instancia", "algoritmo", "alfa", "execucoes", "melhor_medio",
        "melhor_global", "media_folhas_media", "tempo_medio_s",
        "tempo_dp_s", "otimo_referencia", "gap_percentual",
    ]
    with open(caminho_saida, "w", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=colunas)
        escritor.writeheader()
        for (nome, algoritmo, alfa), valores in sorted(grupos.items()):
            melhores = valores["melhores"]
            tempos = valores["tempos"]
            referencia = referencias.get(nome)
            media_melhores = statistics.mean(melhores)
            escritor.writerow({
                "instancia": nome,
                "algoritmo": algoritmo,
                "alfa": alfa,
                "execucoes": len(melhores),
                "melhor_medio": f"{media_melhores:.6f}",
                "melhor_global": max(melhores),
                "media_folhas_media": f"{statistics.mean(valores['medias']):.6f}",
                "tempo_medio_s": f"{statistics.mean(tempos):.9f}",
                "tempo_dp_s": f"{statistics.stdev(tempos) if len(tempos) > 1 else 0:.9f}",
                "otimo_referencia": "" if referencia is None else referencia,
                "gap_percentual": "" if referencia is None else
                    f"{(referencia - media_melhores) / referencia * 100:.6f}",
            })

    print(f"Resumo gravado em {caminho_saida} ({len(grupos)} grupos)")
    if not referencias:
        print("Gap percentual em branco: informe os otimos de referencia para calcula-lo.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("resultados_csv", help="CSV de resultados do programa")
    parser.add_argument("saida_csv", help="caminho do CSV agregado")
    parser.add_argument(
        "--referencias", help="CSV com as colunas instancia,otimo_referencia"
    )
    args = parser.parse_args()
    resumir(args.resultados_csv, args.saida_csv, args.referencias)


if __name__ == "__main__":
    main()
