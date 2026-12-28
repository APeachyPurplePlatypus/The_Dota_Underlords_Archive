import unittest
from pathlib import Path

import proof_class as pc

BOUND = {'module': 'host.dll', 'rva': 0x3430, 'src': 'work/src/m.cpp', 'sym': '?New@M@@', 'toolset': '14.29.30148',
         'flags': ['/Ob3'], 'ref_tier': 'masked'}
LISTED = frozenset({('host.dll', 0x3430)})


class ProofClass(unittest.TestCase):
    def test_bound_record_is_confirmed(self):
        self.assertEqual(pc.proof_class(BOUND, LISTED), pc.CONFIRMED)

    def test_record_without_a_build_recipe_is_unbound(self):
        for field in ('src', 'sym', 'toolset'):
            self.assertEqual(pc.proof_class(BOUND | {field: None}, LISTED), pc.UNBOUND, field)
        self.assertEqual(pc.proof_class(BOUND | {'ref_tier': 'unbound'}, LISTED), pc.UNBOUND)

    def test_record_built_with_the_default_options_is_confirmed(self):
        self.assertEqual(pc.proof_class(BOUND | {'flags': []}, LISTED), pc.CONFIRMED)

    def test_listed_record_with_an_extra_source_rests_on_our_helper(self):
        self.assertEqual(pc.proof_class(BOUND | {'extra_srcs': ['split_initdefaults.py']}, LISTED), pc.OWN_HELPER)

    def test_unlisted_record_with_an_extra_source_is_confirmed(self):
        self.assertEqual(pc.proof_class(BOUND | {'rva': 0x3440, 'extra_srcs': ['libpb.cpp']}, LISTED), pc.CONFIRMED)

    def test_the_list_of_the_repository_is_complete(self):
        self.assertEqual(len(pc.own_helper_functions(Path(__file__).resolve().parents[1])), 7165)


if __name__ == '__main__':
    unittest.main()
