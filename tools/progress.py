"""Regenerate the archive chart from the local dashboard inventory and archived records."""
import argparse
import json
from pathlib import Path

from proof_class import CONFIRMED, OWN_HELPER, UNBOUND, own_helper_functions, proof_class

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('inventory', type=Path)
args = parser.parse_args()
modules = {}
own_helper = own_helper_functions(root)
for name in ('client', 'server', 'host'):
    inventory = args.inventory / f'functions-{name}.dll.json'
    functions = sorted(json.loads(inventory.read_bytes())['functions'])
    with (root / f'data/matches/{name}.jsonl').open(encoding='utf8') as stream:
        rows = {}
        for line in stream:
            row = json.loads(line)
            assert row['module'] == name + '.dll' and row['rva'] not in rows
            rows[row['rva']] = row
    assert len(rows) == sum(addr in rows for addr, *_ in functions)
    classes = {addr: proof_class(row, own_helper) for addr, row in rows.items()}
    hits = [classes.get(addr) == CONFIRMED for addr, *_ in functions]
    modules[name] = dict(
        functions=len(hits), matched=sum(hits),
        bytes=sum(size for _, size, *_ in functions),
        matched_bytes=sum(size for addr, size, *_ in functions if classes.get(addr) == CONFIRMED),
        exact=sum(r.get('ref_tier') == 'exact-refs' and classes[a] == CONFIRMED for a, r in rows.items()),
        **{f'{part}{unit}': sum(size if unit else 1 for addr, size, *_ in functions if classes.get(addr) == part)
           for part in (UNBOUND, OWN_HELPER) for unit in ('', ' bytes')},
        blocks=[]
    )
    for i in range(64):
        block = hits[i * len(hits) // 64:(i + 1) * len(hits) // 64]
        modules[name]['blocks'].append(sum(block) / len(block))

total = {k: sum(m[k] for m in modules.values()) for k in modules['client'] if k != 'blocks'}
for name, m in [*modules.items(), ('Total', total)]:
    print(name, m['matched'], m['functions'], f"{m['matched']/m['functions']:.2%}",
          m['matched_bytes'], m['bytes'], f"{m['matched_bytes']/m['bytes']:.2%}", m['exact'],
          '| not counted:', *(f"{part} {m[part]} {m[part + ' bytes']}" for part in (UNBOUND, OWN_HELPER)))

svg = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1080 540" width="1080" height="540" role="img" aria-labelledby="title">',
       '<title id="title">Dota Underlords function coverage by module and address</title>',
       '<rect width="1080" height="540" rx="20" fill="#101923"/>',
       '<g font-family="Segoe UI,Arial,sans-serif" fill="#f5f7fa">']


def label(x, y, s, size=20, color='#f5f7fa', weight=500, align='start'):
    svg.append(f'<text x="{x}" y="{y}" font-size="{size}" font-weight="{weight}" '
               f'fill="{color}" text-anchor="{align}">{s}</text>')


def tile(x, y, v):
    rgb = [round(a + (b - a) * v) for a, b in zip((43, 57, 76), (77, 239, 186))]
    color = '#%02x%02x%02x' % tuple(rgb)
    svg.append(f'<rect x="{x}" y="{y}" width="13" height="28" rx="2" fill="{color}"/>')


muted = '#b4c5d6'
mint = '#4defba'
for x, title, key, denom in [(30, 'FUNCTIONS CONFIRMED', 'matched', 'functions'),
                              (555, 'CODE BYTES CONFIRMED', 'matched_bytes', 'bytes')]:
    label(x, 42, title, 17, muted, 700)
    label(x, 103, f'{total[key]/total[denom]:.2%}', 54, mint, 700)
    label(x, 138, f'{total[key]:,} / {total[denom]:,}', 22)
label(30, 168, f'Not counted: {total[UNBOUND]:,} without a build recipe, {total[OWN_HELPER]:,} only with a helper file of the project',
      16, muted)
for index, (name, m) in enumerate(modules.items()):
    y = 200 + index * 95
    label(30, y, name + '.dll', 24, weight=700)
    label(1050, y, f"{m['matched']:,} / {m['functions']:,}   ·   {m['matched']/m['functions']:.2%}", 21, align='end')
    for i, value in enumerate(m['blocks']):
        tile(30 + i * 16, y + 15, value)
label(30, 500, 'Function coverage by address, low to high', 20, muted)
label(736, 500, '0%', 18, muted, align='end')
for i in range(12):
    tile(750 + i * 16, 480, i / 11)
label(955, 500, '100%', 18, muted)
svg.append('</g></svg>')
(root / 'docs/progress.svg').write_text('\n'.join(svg) + '\n', encoding='utf8', newline='\n')
