#!/usr/bin/env python3
'''Regression tests for mechanical decompiler-to-C draft conversion.'''
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

import generate_recovered_cpp_draft as draft


class MechanicalDraftTest(unittest.TestCase):
    def test_nested_bitfield_assignment_keeps_expression_balanced(self):
        source = (
            'local._0_3_ = CONCAT12((char)a,\n'
            '                       CONCAT11((char)b,(char)c));\n')
        converted = draft.convert_multiline_field_assignments(source)
        self.assertIn('GHIDRA_WRITE_BITS(local,0,3,(CONCAT12(', converted)
        self.assertNotIn('._0_3_', converted)

    def test_bitfield_assignment_in_comma_expression(self):
        source = (
            'if ((a == 1) || (local._0_1_ = DAT_00400000,\n'
            '                    (other & 4) != 0)) { local = 1; }\n')
        converted = draft.convert_multiline_field_assignments(source)
        self.assertIn('GHIDRA_ASSIGN_BITS(local,0,1,(DAT_00400000)),', converted)
        self.assertIn('(other & 4) != 0', converted)

    def test_string_symbol_word_access_uses_memory_reader(self):
        match = draft.FIELD.search('s_SOUND_00400000._4_4_')
        self.assertIsNotNone(match)
        self.assertEqual(
            draft.read_field(match),
            'GHIDRA_READ_MEMORY_BITS(s_SOUND_00400000,4,4)')

    def test_global_address_arithmetic_is_byte_addressed(self):
        source = (
            'p = &DAT_004a1b68 + index * 0x48;\n'
            'q = (&DAT_004bbe80)[index];\n')
        converted = draft.use_byte_addresses_for_global_arithmetic(source)
        self.assertIn(
            'p = (u8 *)GHIDRA_IMAGE_ADDRESS(0x004a1b68u) + index * 0x48;',
            converted)
        self.assertIn('q = (&DAT_004bbe80)[index];', converted)

    def test_callback_argument_casts_do_not_recast_function_header(self):
        source = (
            'void FUN_0047c2aa(void *self, LPTHREAD_START_ROUTINE fn);\n'
            'FUN_0047c2aa(self,FUN_0047c647,1);\n'
            'EnumThreadWindows(thread,lpfn,param);\n')
        converted = draft.cast_callback_arguments(source)
        self.assertIn('void FUN_0047c2aa(', converted)
        self.assertIn(
            'FUN_0047c2aa(self,(LPTHREAD_START_ROUTINE)FUN_0047c647,1);',
            converted)
        self.assertIn('EnumThreadWindows(thread,(WNDENUMPROC)lpfn,param);', converted)

    def test_nonvoid_tail_call_preserves_native_eax_result(self):
        source = (
            'u32 __cdecl FUN_00480fe0(uint param_1)\n'
            '{\n'
            '  FUN_004828b0(param_1,1);\n'
            '  return;\n'
            '}\n')
        self.assertTrue(draft.native_tail_call_preserves_eax('00480fe0'))
        self.assertIn(
            'return FUN_004828b0(param_1,1);',
            draft.repair_nonvoid_tail_call(source, '00480fe0'))

    def test_adjacent_fake_stack_slots_share_one_byte_arena(self):
        source = (
            'u32 __cdecl FUN_00400000(void)\n'
            '{\n'
            '  u8 local_8;\n'
            '  u8 uStack_7;\n'
            '  local_8 = 1;\n'
            '  uStack_7 = 2;\n'
            '  return 0;\n'
            '}\n')
        converted = draft.preserve_ghidra_stack_layout(
            source, '00400000')
        self.assertIn(
            'u8 GhidraLocals_00400000[0x1 + sizeof(u8)];', converted)
        self.assertIn(
            '#define local_8 (*(u8 *)(GhidraLocals_00400000 + 0x0))',
            converted)
        self.assertNotIn('uStack_7;', converted)

    def test_full_corpus_generates_all_records_without_assignment_lvalues(self):
        text, records = draft.generate(draft.SOURCE, 'c')
        self.assertEqual(len(records), 2743)
        self.assertEqual(text.count('// Native address 0x'), 2743)
        self.assertNotRegex(text, r'\._[0-9]+_[0-9]+_\s*=')
        self.assertIn('#define DAT_004bcbb8', text)
        self.assertIn('NativeFunction *', text)
        self.assertIn('GHIDRA_IMAGE_ADDRESS', text)
        self.assertNotRegex(text, r'&_?DAT_[0-9A-Fa-f]{8}\s*\+')
        self.assertIn('Native_004817e0', text)
        self.assertNotIn('_strncpy(', text)
        self.assertNotIn('MoveToXY(', text)
        self.assertNotIn('*)(uintptr_t)0x004', text)
        self.assertNotIn('GhidraMethod_', text)
        self.assertNotIn('GhidraTemplate_', text)
        self.assertNotIn('LOCK();', text)
        self.assertNotIn('UNLOCK();', text)
        self.assertIn('Native_004746ad', text)
        self.assertIn('Native_0040133e', text)
        self.assertIn('Native_0047c4da', text)
        self.assertIn('return FUN_004828b0(param_1,1);', text)
        self.assertIn('GhidraGetModuleHandleA(', text)


if __name__ == '__main__':
    unittest.main()
