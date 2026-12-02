"""Resumo offline do CSV MMW03, sem exportar datas absolutas ou palavras medidas."""

import argparse
import csv
import json
from collections import Counter, defaultdict
from datetime import datetime
from pathlib import Path
from statistics import median


STATUS, SEQ, AGE = "reg_12288", "reg_12289", "reg_12290"


def word(value):
    try:
        n = int(value)
    except (TypeError, ValueError):
        return None
    return n if 0 <= n <= 65535 else None


def analyze(stream, hours=1):
    fields = stream.readline()
    if not fields:
        raise ValueError("CSV vazio")
    delimiter = ";" if fields.count(";") > fields.count(",") else ","
    names = next(csv.reader([fields], delimiter=delimiter))
    timestamps = [name for name in names if not name.startswith("reg_")]
    if len(timestamps) != 1 or not {STATUS, SEQ, AGE}.issubset(names):
        raise ValueError("Esquema não reconhecido: é necessário tempo, estado, sequência e idade")
    time_key = timestamps[0]
    gaps, statuses, ages, sequence = Counter(), Counter(), Counter(), Counter()
    bins = defaultdict(Counter)
    first = previous = last = oldest = None
    previous_seq = None
    bad_stamp = rows = invalid_shape = 0
    span_s = hours * 3600
    for row in csv.DictReader(stream, delimiter=delimiter, fieldnames=names):
        rows += 1
        if None in row or None in row.values():
            invalid_shape += 1
        try:
            stamp = datetime.fromisoformat(row[time_key])
        except (TypeError, ValueError):
            bad_stamp += 1
            continue
        if first is None:
            first = stamp
        oldest = stamp if oldest is None else min(oldest, stamp)
        last = stamp if last is None else max(last, stamp)
        if previous is not None:
            gaps[(stamp - previous).total_seconds()] += 1
        previous = stamp
        status, seq, age = (word(row[k]) for k in (STATUS, SEQ, AGE))
        statuses[status] += 1
        ages[age] += 1
        if seq is not None and previous_seq is not None:
            sequence["igual" if seq == previous_seq else "aumentou" if seq > previous_seq else "diminuiu"] += 1
        previous_seq = seq
        idx = int((stamp - first).total_seconds() // span_s)
        b = bins[idx]
        b["rows"] += 1
        if status is not None:
            b["status"] += 1
            b["valid"] += bool(status & 1)
    positives = sorted((delta, count) for delta, count in gaps.items() if delta > 0)
    total = sum(count for _, count in positives)
    rank1, rank2 = (total - 1) // 2, total // 2
    central, pos = [], 0
    for delta, count in positives:
        central.extend(delta for rank in (rank1, rank2) if pos <= rank < pos + count)
        pos += count
    summary = {
        "rows": rows, "columns": len(names), "timestamp_column": time_key,
        "delimiter": delimiter, "first": str(first), "min": str(oldest), "last": str(last),
        "invalid_timestamp": bad_stamp, "invalid_row_width": invalid_shape,
        "positive_dt_median_s": median(central) if central else None,
        "dt_1s": gaps[1], "dt_60s": gaps[60], "same_timestamp": gaps[0],
        "negative_dt": sum(count for delta, count in gaps.items() if delta < 0),
        "gaps_gt_2s": sum(count for delta, count in gaps.items() if delta > 2),
        "largest_gap_s": max(gaps, default=0),
        "status": {str(key): count for key, count in statuses.most_common()},
        "sequence": dict(sequence), "age_zero": ages[0],
        "age_nonzero": sum(count for key, count in ages.items() if key not in (None, 0)),
        "age_missing": ages[None],
    }
    if not bins:
        return summary, []
    derived = []
    for idx in range(0, max(bins) + 1):
        b = bins.get(idx, {})
        found = b.get("status", 0)
        derived.append({
            "t_s": idx * span_s, "registros": b.get("rows", 0),
            "validos_pct": round(100 * b.get("valid", 0) / found, 1) if found else None,
        })
    return summary, derived


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("entrada", type=Path)
    p.add_argument("--derivado", type=Path, help="JSON só com tempo relativo e indicadores horários")
    args = p.parse_args()
    if args.derivado and args.derivado.resolve() == args.entrada.resolve():
        p.error("a saída não pode sobrescrever o original")
    with args.entrada.open(encoding="utf-8-sig", newline="") as stream:
        summary, derived = analyze(stream)
    print(json.dumps(summary, ensure_ascii=False))
    if args.derivado:
        with args.derivado.open("x", encoding="utf-8") as stream:
            json.dump(derived, stream, ensure_ascii=False, separators=(",", ":"))
            stream.write("\n")


if __name__ == "__main__":
    main()
