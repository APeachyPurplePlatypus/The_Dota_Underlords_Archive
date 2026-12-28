"""How well a match record is proven. Only confirmed records count in the main percentage."""
import csv
from pathlib import Path

CONFIRMED = 'confirmed'
UNBOUND = 'unbound'
OWN_HELPER = 'own-helper'
# Records of generated protobuf code that match only beside a helper file of the project, as counted on 2026-12-25.
OWN_HELPER_LIST = Path('data/own-helper-rows.tsv')


def own_helper_functions(root):
    with (root / OWN_HELPER_LIST).open(encoding='utf8', newline='') as listed:
        return frozenset((row['module'], int(row['rva'], 0)) for row in csv.DictReader(listed, delimiter='\t'))


def is_bound(row):
    """The record names a source, a symbol and a compiler version. Empty flags mean the default options."""
    return row.get('ref_tier') != 'unbound' and bool(row.get('src') and row.get('sym') and row.get('toolset'))


def proof_class(row, own_helper):
    """A listed record that was bound to another recipe since names no extra source any more and counts again."""
    if not is_bound(row):
        return UNBOUND
    if row.get('extra_srcs') and (row['module'], row['rva']) in own_helper:
        return OWN_HELPER
    return CONFIRMED
