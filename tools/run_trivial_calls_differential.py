#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'trivial_calls.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

V = 1  # void return; C++ and native snapshots both normalize it to zero.
U8 = 2
U32 = 3
U16 = 4
PTR_OFFSET = 5
PTR_ARGUMENT0 = 6
PTR_MODULE_OFFSET = 7
PTR_OBJECT_POINTER = 8
PTR_ARGUMENT1 = 9
SELECT_PACKED_4183F7 = 10
U64 = 11
OBJECT_SIZE = 0x4000

# (thiscall, external argument count, cleanup performed by the callee, result)
CALL_SPECS = {
    0x00427B5C: (False, 0, 0, V),
    0x004179A5: (True, 2, 8, PTR_ARGUMENT0),
    0x0042855F: (False, 4, 0, U16),
    0x00453B6D: (True, 2, 8, U32),
    0x004072FC: (True, 1, 4, U8),
    0x00451C2A: (True, 1, 4, V),
    0x00451CEA: (True, 1, 4, V),
    0x0040E240: (True, 1, 4, V),
    0x0041799A: (True, 0, 0, V),
    0x0042B510: (True, 0, 0, V),
    0x00451A44: (True, 0, 0, V),
    0x0046D42F: (True, 0, 0, V),
    0x0047C29F: (True, 0, 0, V),
    0x0047C5A9: (True, 0, 0, V),
    0x0047F96B: (False, 0, 0, V),
    0x0040B913: (False, 0, 0, U8),
    0x004195A0: (False, 0, 0, V),
    0x00426806: (False, 0, 0, V),
    0x0042B0A0: (False, 0, 0, V),
    0x0042B07F: (False, 0, 0, V),
    0x0042B2C8: (False, 0, 0, V),
    0x0042B2E9: (False, 0, 0, V),
    0x0040E3D0: (True, 0, 0, U32),
    0x00410598: (True, 0, 0, U32),
    0x004108E9: (True, 1, 4, U32),
    0x004108FB: (True, 0, 0, U32),
    0x00413EF1: (False, 0, 0, U32),
    0x004143A4: (False, 0, 0, U32),
    0x004143AE: (False, 0, 0, U32),
    0x00416DFA: (False, 0, 0, U32),
    0x0041947E: (False, 0, 0, U32),
    0x0041C3B0: (False, 0, 0, U8),
    0x004758A0: (True, 3, 12, U32),
    0x004805C9: (False, 0, 0, U32),
    0x00480580: (False, 0, 0, U32),
    0x00480612: (False, 0, 0, U32),
    0x0048061D: (False, 0, 0, U32),
    0x0047F96C: (False, 2, 8, U32),
    0x00426871: (False, 1, 0, U32),
    0x0040F941: (False, 2, 0, V),
    0x0042689A: (False, 1, 0, U32),
    0x004268AA: (False, 1, 0, U32),
    0x004268BC: (False, 1, 0, U32),
    0x00426AA8: (False, 1, 0, U32),
    0x00406906: (False, 1, 0, U32),
    0x004327E0: (False, 0, 0, V),
    0x0042B4D0: (False, 0, 0, V),
    0x0042C45A: (False, 0, 0, V),
    0x004327EA: (False, 0, 0, V),
    0x004431A0: (False, 0, 0, V),
    0x00435AA8: (False, 0, 0, V),
    0x004431AA: (False, 0, 0, V),
    0x00453FFE: (False, 0, 0, V),
    0x0045418A: (False, 0, 0, V),
    0x004544CE: (False, 0, 0, V),
    0x00449AC0: (False, 0, 0, V),
    0x0044FA10: (False, 0, 0, V),
    0x0043334A: (False, 0, 0, V),
    0x0043327A: (True, 0, 0, PTR_OFFSET),
    0x00449AD9: (False, 0, 0, V),
    0x0043515A: (False, 0, 0, V),
    0x00435173: (False, 0, 0, V),
    0x00455FD0: (False, 0, 0, V),
    0x00455FDA: (False, 0, 0, V),
    0x0045F880: (False, 0, 0, V),
    0x0045F8BF: (False, 0, 0, V),
    0x0047C50E: (False, 0, 0, V),
    0x0047C638: (False, 0, 0, V),
    0x0040B0B8: (True, 0, 0, U32),
    0x0040B0E8: (True, 0, 0, U32),
    0x0040D9C4: (False, 1, 4, U8),
    0x0040D955: (True, 1, 4, V),
    0x0040DAD3: (True, 1, 4, U32),
    0x0040DAFB: (True, 2, 8, V),
    0x0040DB3E: (True, 1, 4, U8),
    0x0041A028: (True, 1, 4, U32),
    0x0041A058: (True, 1, 4, V),
    0x0041A07F: (True, 1, 4, V),
    0x0041A0C0: (True, 0, 0, V),
    0x0041A0F3: (True, 0, 0, V),
    0x0040E1A0: (True, 1, 4, V),
    0x0040DBED: (True, 1, 4, V),
    0x0040DC23: (True, 1, 4, V),
    0x0040FC3B: (True, 1, 4, V),
    0x00420B17: (False, 1, 0, U32),
    0x00420B98: (False, 1, 0, U32),
    0x00425AF0: (True, 1, 4, U32),
    0x00449C36: (False, 1, 0, U32),
    0x00449C55: (False, 1, 0, U32),
    0x00449C7A: (False, 1, 0, U32),
    0x0046A75C: (True, 0, 0, V),
    0x004735FE: (True, 0, 0, V),
    0x00409BF2: (True, 0, 0, U32),
    0x0040A778: (True, 0, 0, U32),
    0x00409C11: (True, 0, 0, U32),
    0x0045C0EE: (True, 0, 0, U32),
    0x0044A1D4: (True, 0, 0, U8),
    0x0044A1F9: (True, 1, 4, U8),
    0x0040DC60: (True, 1, 4, PTR_ARGUMENT0),
    0x0040DC97: (True, 1, 4, PTR_ARGUMENT0),
    0x0040FAC0: (False, 1, 0, U32),
    0x0040FB00: (False, 1, 0, U8),
    0x0040FB50: (True, 0, 0, U32),
    0x0040FC87: (True, 0, 0, U32),
    0x0040FCB1: (True, 0, 0, U8),
    0x0040FCE2: (True, 0, 0, U16),
    0x004174A2: (False, 1, 0, U32),
    0x0040FD82: (True, 1, 4, U8),
    0x0040FD9B: (True, 1, 4, U16),
    0x0040FD1A: (True, 0, 0, U32),
    0x0040FDDA: (True, 0, 0, U32),
    0x004183F7: (True, 1, 4, SELECT_PACKED_4183F7),
    0x00418C00: (True, 0, 0, U16),
    0x0040BE60: (False, 1, 0, PTR_MODULE_OFFSET),
    0x0040BE92: (False, 1, 0, PTR_MODULE_OFFSET),
    0x0040E3A0: (True, 0, 0, PTR_OFFSET),
    0x00402544: (True, 1, 4, U32),
    0x004262A2: (True, 2, 8, V),
    0x0042B010: (True, 0, 0, U32),
    0x00474290: (True, 0, 0, U32),
    0x00449B7B: (False, 1, 0, U8),
    0x0045C052: (True, 0, 0, V),
    0x00426A3C: (False, 3, 0, V),
    0x00426A71: (False, 3, 0, V),
    0x0040C63A: (True, 0, 0, U8),
    0x0040C6EA: (True, 0, 0, U8),
    0x0040C72A: (True, 0, 0, U32),
    0x0040C74C: (True, 0, 0, U32),
    0x0040C76E: (True, 0, 0, U32),
    0x0041A130: (True, 0, 0, PTR_OFFSET),
    0x0041C460: (True, 1, 4, U32),
    0x004269F6: (False, 2, 0, U16),
    0x00427837: (False, 1, 0, U16),
    0x0042A9B0: (True, 2, 8, V),
    0x0042AE10: (True, 2, 8, V),
    0x00435182: (False, 1, 0, U32),
    0x00439576: (False, 1, 0, U8),
    0x0043B420: (False, 2, 0, U32),
    0x0043D0B1: (False, 1, 0, U32),
    0x0043F54C: (False, 2, 0, U32),
    0x00442718: (True, 1, 4, V),
    0x00449AE8: (False, 1, 0, U8),
    0x00449B27: (False, 1, 0, U32),
    0x0044F7F0: (True, 1, 4, U32),
    0x00455C3A: (False, 1, 0, U32),
    0x00427F04: (False, 2, 0, U8),
    0x00427F2E: (False, 1, 0, PTR_ARGUMENT0),
    0x00427F54: (False, 2, 0, U16),
    0x0042852F: (False, 1, 0, V),
    0x00435CD1: (False, 1, 0, U32),
    0x0040D6E0: (True, 0, 0, U8),
    0x0040D6BF: (True, 1, 4, U8),
    0x0040D931: (True, 0, 0, U32),
    0x0040DBA3: (True, 1, 4, V),
    0x0040DBC6: (True, 1, 4, V),
    0x0040DCCE: (True, 1, 4, PTR_ARGUMENT0),
    0x0040DDAF: (True, 1, 4, PTR_ARGUMENT0),
    0x0040D73B: (True, 1, 4, U8),
    0x00468C7D: (False, 2, 0, U32),
    0x0041EDF7: (False, 3, 0, V),
    0x004848C0: (False, 2, 0, U32),
    0x0040EA71: (False, 1, 0, U32),
    0x0041F480: (True, 2, 8, U32),
    0x00481190: (False, 2, 0, PTR_ARGUMENT0),
    0x004834D0: (False, 1, 0, U32),
    0x004837D0: (False, 0, 0, V),
    0x004839B0: (False, 0, 0, V),
    0x00483730: (False, 1, 0, U32),
    0x004836E0: (False, 1, 0, U32),
    0x0047D723: (False, 3, 0, V),
    0x004813C0: (False, 1, 0, U32),
    0x00480788: (False, 2, 8, V),
    0x00481280: (False, 3, 0, U32),
    0x00484B60: (False, 3, 0, PTR_ARGUMENT0),
    0x00480B30: (False, 3, 0, PTR_ARGUMENT0),
    0x004826F0: (False, 2, 0, PTR_ARGUMENT0),
    0x0047FB4C: (False, 1, 0, U32),
    0x0042F840: (True, 5, 20, V),
    0x0042F810: (True, 5, 20, PTR_OFFSET),
    0x0047F905: (False, 4, 0, V),
    0x0047E621: (False, 6, 0, V),
    0x00403262: (True, 0, 0, U32),
    0x00403420: (True, 0, 0, PTR_OFFSET),
    0x00403600: (True, 0, 0, PTR_OFFSET),
    0x004077D0: (True, 0, 0, U32),
    0x00407D78: (True, 4, 16, V),
    0x00407DC4: (True, 1, 4, V),
    0x0040D4A7: (True, 4, 16, V),
    0x0040D4F3: (True, 1, 4, V),
    0x0045D2BD: (True, 1, 4, U8),
    0x0045D305: (True, 1, 4, U8),
    0x0045D350: (True, 1, 4, U32),
    0x0045D37A: (True, 1, 4, U32),
    0x0045D3A2: (True, 1, 4, U32),
    0x0045D3CC: (True, 1, 4, U32),
    0x00474A70: (True, 0, 0, PTR_OFFSET),
    0x0042FA20: (True, 0, 0, V),
    0x0042FA40: (True, 0, 0, V),
    0x00451A07: (True, 0, 0, PTR_OFFSET),
    0x0047B2B0: (True, 0, 0, PTR_OFFSET),
    0x0044F9EF: (False, 0, 0, V),
    0x004785E5: (False, 0, 0, V),
    0x0041004D: (True, 3, 12, V),
    0x00410077: (True, 3, 12, V),
    0x0042FAB0: (True, 7, 28, V),
    0x0042FA70: (True, 7, 28, PTR_OFFSET),
    0x0040B830: (True, 0, 0, PTR_OFFSET),
    0x004096F2: (True, 0, 0, U32),
    0x0040AC82: (True, 2, 8, PTR_OFFSET),
    0x0040FB78: (True, 0, 0, V),
    0x0040FBA9: (True, 1, 4, V),
    0x00418AE0: (True, 0, 0, PTR_OFFSET),
    0x004430B0: (True, 0, 0, PTR_OFFSET),
    0x00432AA1: (True, 1, 4, U8),
    0x0040D9EE: (True, 0, 0, U32),
    0x0045D7F4: (True, 0, 0, V),
    0x00473179: (True, 0, 0, V),
    0x00406D87: (True, 1, 4, U32),
    0x0040709A: (True, 2, 8, U8),
    0x0041DE30: (True, 1, 4, U8),
    0x0041DE70: (True, 1, 4, U8),
    0x0041DEB0: (True, 1, 4, U8),
    0x0041DEF0: (True, 1, 4, U8),
    0x0041DF30: (True, 1, 4, U8),
    0x00407757: (True, 0, 0, PTR_OFFSET),
    0x00430A07: (False, 5, 0, V),
    0x004742C0: (True, 1, 4, U32),
    0x00409C47: (True, 0, 0, U32),
    0x0045C614: (True, 2, 8, U8),
    0x0042F090: (False, 2, 0, V),
    0x0042E42B: (False, 4, 0, V),
    0x00410506: (True, 1, 4, U32),
    0x00410470: (True, 1, 4, U32),
    0x0041ED5C: (False, 3, 0, V),
    0x0040D623: (True, 3, 12, U8),
    0x0041F8E0: (True, 0, 0, PTR_OFFSET),
    0x004093EF: (True, 1, 4, PTR_ARGUMENT0),
    0x0045C57A: (True, 2, 8, U8),
    0x004731EC: (True, 0, 0, PTR_OFFSET),
    0x0044F940: (True, 0, 0, PTR_OFFSET),
    0x004032B0: (True, 0, 0, PTR_OFFSET),
    0x004036A0: (True, 1, 4, V),
    0x00418AC0: (True, 0, 0, PTR_OFFSET),
    0x00418AA0: (True, 0, 0, PTR_OFFSET),
    0x00425A90: (True, 0, 0, PTR_OFFSET),
    0x00406580: (True, 0, 0, PTR_OFFSET),
    0x0042B4B0: (True, 0, 0, PTR_OFFSET),
    0x0044F860: (True, 1, 4, U32),
    0x0044F7D0: (True, 1, 4, U32),
    0x0040BEB8: (False, 1, 0, PTR_MODULE_OFFSET),
    0x0040948A: (True, 1, 4, PTR_ARGUMENT0),
    0x0040FD4A: (True, 0, 0, PTR_OBJECT_POINTER),
    0x0041A190: (False, 1, 0, U32),
    0x00477ADC: (True, 1, 0, U8),
    0x00456079: (False, 1, 4, PTR_MODULE_OFFSET),
    0x0044FA7E: (False, 1, 0, U64),
    0x0044FA1F: (False, 2, 8, PTR_ARGUMENT0),
    0x0045602B: (True, 0, 0, U32),
    0x004560F0: (True, 0, 0, U32),
    0x00453840: (False, 2, 0, V),
    0x004072BD: (True, 0, 0, U8),
    0x00407907: (True, 1, 4, U32),
    0x0047FD13: (False, 3, 0, V),
    0x0047FCC3: (False, 2, 0, U32),
    0x00420AB6: (False, 1, 0, U8),
    0x00420B42: (False, 1, 0, U8),
    0x00449BAC: (False, 1, 0, U8),
    0x0044A842: (True, 1, 4, V),
    0x0042697E: (False, 2, 0, U32),
    0x0043FC1A: (True, 0, 0, U8),
    0x0043E340: (True, 0, 0, PTR_OFFSET),
    0x0044171E: (False, 1, 0, U8),
    0x00461C40: (True, 0, 0, PTR_OFFSET),
    0x0040B118: (False, 0, 0, V),
    0x0040B10E: (False, 0, 0, V),
    0x0040B592: (False, 0, 0, V),
    0x0042B47F: (False, 0, 0, V),
    0x0042C88D: (False, 0, 0, U16),
    0x00433340: (False, 0, 0, V),
    0x00435150: (False, 0, 0, V),
    0x00435169: (False, 0, 0, V),
    0x00449ACF: (False, 0, 0, V),
    0x0047439E: (False, 0, 0, V),
    0x0047435F: (False, 0, 0, V),
    0x0045F89E: (False, 0, 0, V),
    0x0042B401: (False, 0, 0, V),
    0x0042B440: (False, 0, 0, V),
    0x0042B422: (False, 0, 0, V),
    0x0042B461: (False, 0, 0, V),
    0x0042B4A0: (False, 0, 0, V),
    0x00413652: (False, 0, 0, U32),
    0x0041957F: (False, 0, 0, V),
    0x0041EF4F: (False, 0, 0, V),
    0x0041EF8E: (False, 0, 0, V),
    0x00425B7F: (False, 0, 0, V),
    0x0041F838: (False, 2, 0, V),
    0x00449CD2: (False, 0, 0, V),
    0x0041C4D0: (False, 0, 0, V),
    0x0041C4DA: (False, 0, 0, V),
    0x0041DD50: (True, 0, 0, PTR_OFFSET),
    0x0042B520: (True, 0, 0, PTR_OFFSET),
    0x0042B302: (False, 0, 0, V),
    0x0042B2F8: (False, 0, 0, V),
    0x0042B31B: (False, 0, 0, V),
    0x0042B311: (False, 0, 0, V),
    0x0042B334: (False, 0, 0, V),
    0x0042B32A: (False, 0, 0, V),
    0x0042B34D: (False, 0, 0, V),
    0x0042B343: (False, 0, 0, V),
    0x0042B366: (False, 0, 0, V),
    0x0042B35C: (False, 0, 0, V),
    0x0042B37F: (False, 0, 0, V),
    0x0042B375: (False, 0, 0, V),
    0x0042B398: (False, 0, 0, V),
    0x0042B38E: (False, 0, 0, V),
    0x0042B3B1: (False, 0, 0, V),
    0x0042B3A7: (False, 0, 0, V),
    0x0042B3CA: (False, 0, 0, V),
    0x0042B3C0: (False, 0, 0, V),
    0x0042B3E3: (False, 0, 0, V),
    0x0042B3D9: (False, 0, 0, V),
    0x004284BC: (False, 0, 0, U16),
    0x004284C5: (False, 0, 0, U16),
    0x00427040: (False, 0, 0, U16),
    0x00427E77: (False, 0, 0, V),
    0x00427C37: (False, 0, 0, V),
    0x0040B8B0: (True, 0, 0, U8),
    0x0040B890: (True, 0, 0, V),
    0x0040E230: (True, 0, 0, U32),
    0x0040E2B0: (True, 0, 0, U32),
    0x0040E450: (True, 0, 0, U32),
    0x0042A4E7: (True, 0, 0, U16),
    0x00410950: (True, 0, 0, U32),
    0x00410970: (True, 0, 0, U32),
    0x00410990: (True, 0, 0, U32),
    0x0041A170: (True, 0, 0, U32),
    0x0041C2B0: (True, 0, 0, U8),
    0x0041C2D0: (True, 0, 0, U8),
    0x0041C310: (True, 0, 0, U8),
    0x0041C330: (True, 0, 0, U8),
    0x0041DD70: (True, 0, 0, U8),
    0x0041DDB0: (True, 0, 0, U8),
    0x0041DDF0: (True, 0, 0, U8),
    0x0041DF90: (True, 0, 0, U8),
    0x0041DFB0: (True, 0, 0, U8),
    0x0041DFD0: (True, 0, 0, U8),
    0x0041DFF0: (True, 0, 0, U8),
    0x0041E010: (True, 0, 0, U8),
    0x0041E030: (True, 0, 0, U8),
    0x00425AB0: (True, 0, 0, U8),
    0x00425AD0: (True, 0, 0, U8),
    0x00425B30: (True, 0, 0, U8),
    0x00425B50: (True, 0, 0, U8),
    0x00425C26: (True, 0, 0, U32),
    0x00425C37: (True, 0, 0, U32),
    0x004262D2: (True, 0, 0, U32),
    0x0042A950: (True, 0, 0, U8),
    0x0042A990: (True, 0, 0, U16),
    0x004327A0: (True, 0, 0, U8),
    0x004327C0: (True, 0, 0, U8),
    0x0043E320: (True, 0, 0, U8),
    0x0043E480: (False, 0, 0, V),
    0x0043E48F: (False, 0, 0, V),
    0x0043E4BE: (False, 0, 0, V),
    0x0043E515: (False, 1, 0, U32),
    0x0044F7B0: (True, 0, 0, U32),
    0x0044F9A0: (True, 0, 0, U8),
    0x0044F9C0: (True, 0, 0, U8),
    0x00451A4F: (True, 0, 0, U32),
    0x00451A60: (True, 0, 0, U32),
    0x0040DFD0: (True, 0, 0, U8),
    0x0040E1D0: (True, 0, 0, U32),
    0x0040FE0E: (True, 0, 0, U32),
    0x00418E10: (True, 0, 0, U8),
    0x00419320: (True, 0, 0, U32),
    0x00455D83: (True, 0, 0, U32),
    0x0045F670: (True, 0, 0, U32),
    0x0044F8F0: (True, 0, 0, U32),
    0x00472860: (True, 0, 0, U32),
    0x00472870: (True, 0, 0, U32),
    0x0047B340: (True, 0, 0, U32),
    0x0047B400: (True, 0, 0, U32),
    0x00403360: (True, 0, 0, PTR_OFFSET),
    0x0041EF20: (True, 0, 0, PTR_OFFSET),
    0x00451A71: (True, 0, 0, PTR_OFFSET),
    0x00451A82: (True, 0, 0, PTR_OFFSET),
    0x00455DA8: (True, 0, 0, U32),
    0x00455DCF: (True, 0, 0, U32),
    0x00455DF6: (True, 0, 0, U32),
    0x00455E1D: (True, 0, 0, U32),
    0x00455E44: (True, 0, 0, U32),
    0x00455E6B: (True, 0, 0, U32),
    0x00455E92: (True, 0, 0, U32),
    0x00455EB9: (True, 0, 0, U32),
    0x00455EE0: (True, 0, 0, U32),
    0x00455F07: (True, 0, 0, U32),
    0x00455F2E: (True, 0, 0, U32),
    0x00455F55: (True, 0, 0, U32),
    0x00455F7C: (True, 0, 0, U32),
    0x00455FA3: (True, 0, 0, U32),
    0x00455D93: (True, 1, 4, V),
    0x00455DB9: (True, 1, 4, V),
    0x00455DE0: (True, 1, 4, V),
    0x00455E07: (True, 1, 4, V),
    0x00455E2E: (True, 1, 4, V),
    0x00455E55: (True, 1, 4, V),
    0x00455E7C: (True, 1, 4, V),
    0x00455EA3: (True, 1, 4, V),
    0x00455ECA: (True, 1, 4, V),
    0x00455EF1: (True, 1, 4, V),
    0x00455F18: (True, 1, 4, V),
    0x00455F3F: (True, 1, 4, V),
    0x00455F66: (True, 1, 4, V),
    0x00455F8D: (True, 1, 4, V),
    0x00455FB4: (True, 1, 4, V),
    0x0041C2F0: (True, 1, 4, V),
    0x0041DD90: (True, 1, 4, V),
    0x0041DDD0: (True, 1, 4, V),
    0x0041DE10: (True, 1, 4, V),
    0x0041DE50: (True, 1, 4, V),
    0x0041DE90: (True, 1, 4, V),
    0x0041DED0: (True, 1, 4, V),
    0x0041DF10: (True, 1, 4, V),
    0x0041DF50: (True, 1, 4, V),
    0x0042AF70: (True, 0, 0, U16),
    0x0042AFB0: (True, 0, 0, U16),
    0x0042AFD0: (True, 0, 0, U16),
    0x0042AFF0: (True, 0, 0, U16),
    0x0042AF90: (True, 1, 4, V),
    0x0041C370: (True, 0, 0, PTR_OFFSET),
    0x0042C430: (True, 0, 0, V),
    0x00403320: (True, 0, 0, PTR_OFFSET),
    0x0040B8C0: (True, 0, 0, PTR_OFFSET),
    0x0040BE00: (True, 1, 4, V),
    0x0040BE20: (True, 1, 4, V),
    0x0040BE40: (True, 0, 0, U32),
    0x0040D261: (True, 0, 0, U16),
    0x0040D277: (True, 1, 4, V),
    0x0040DFB0: (True, 1, 4, V),
    0x0040DFF0: (True, 1, 4, V),
    0x0040E010: (True, 1, 4, V),
    0x0040E180: (True, 1, 4, V),
    0x004184D1: (True, 2, 8, V),
    0x004184EB: (True, 1, 4, V),
    0x00418504: (True, 0, 0, U32),
    0x00418518: (True, 1, 4, V),
    0x00418531: (True, 0, 0, U32),
    0x0041F980: (True, 0, 0, PTR_OFFSET),
    0x0042A910: (True, 0, 0, U16),
    0x0042A930: (True, 0, 0, U32),
    0x0042AA40: (True, 1, 4, V),
    0x0042AC50: (True, 1, 4, V),
    0x0042AD90: (True, 1, 4, V),
    0x0042ADB0: (True, 1, 4, V),
    0x0042C410: (True, 1, 4, V),
    0x00443140: (True, 1, 4, V),
    0x0044F960: (True, 1, 4, V),
    0x00453E81: (True, 1, 4, V),
    0x0045BA9E: (True, 1, 4, V),
    0x00461C70: (True, 0, 0, PTR_OFFSET),
    0x00461C90: (True, 0, 0, PTR_OFFSET),
    0x0046367B: (True, 1, 4, V),
    0x00472880: (True, 1, 4, V),
    0x004728A0: (True, 1, 4, V),
    0x00472A30: (True, 1, 4, V),
    0x00472A10: (True, 1, 4, V),
    0x00472DC0: (True, 1, 4, U32),
    0x00472FD0: (True, 1, 4, V),
    0x00472FF0: (True, 0, 0, PTR_OFFSET),
    0x004730F0: (True, 1, 4, V),
    0x00474AC0: (True, 0, 0, PTR_OFFSET),
    0x0047C567: (True, 1, 4, V),
    0x0047C57D: (True, 1, 4, V),
    0x0047C593: (True, 1, 4, V),
    0x004350F0: (True, 1, 4, V),
    0x00435110: (True, 1, 4, V),
    0x00435130: (True, 1, 4, V),
    0x0043E440: (True, 1, 4, V),
    0x0043E460: (True, 1, 4, V),
    0x00451C03: (True, 1, 4, V),
    0x00455D6A: (True, 1, 4, V),
    0x00443100: (True, 1, 4, V),
    0x00443120: (True, 1, 4, V),
    0x00442613: (True, 1, 4, V),
    0x00443160: (True, 1, 4, V),
    0x00443180: (True, 1, 4, V),
    0x0044F980: (True, 1, 4, V),
    0x00451EA0: (True, 1, 4, V),
    0x00455D54: (True, 1, 4, V),
    0x0045B850: (True, 1, 4, V),
    0x0045B870: (True, 1, 4, V),
    0x0045B890: (True, 1, 4, V),
    0x0045B8B0: (True, 1, 4, V),
    0x0045B8D0: (True, 1, 4, V),
    0x0045B8F0: (True, 1, 4, V),
    0x0042AA60: (True, 1, 4, V),
    0x0042AC10: (True, 1, 4, V),
    0x0042AC30: (True, 1, 4, V),
    0x0042AC70: (True, 1, 4, V),
    0x0042ACB0: (True, 1, 4, V),
    0x0042ACD0: (True, 1, 4, V),
    0x0042AD30: (True, 1, 4, V),
    0x0042AD50: (True, 1, 4, V),
    0x0042AEF0: (True, 1, 4, V),
    0x0042AF10: (True, 1, 4, V),
    0x0042AF30: (True, 1, 4, V),
    0x0042AF50: (True, 1, 4, V),
    0x0044F920: (True, 0, 0, U32),
    0x00451EB9: (True, 0, 0, U8),
    0x004036C0: (True, 0, 0, U32),
    0x0040BE7D: (False, 1, 0, U32),
    0x0040E070: (True, 0, 0, U32),
    0x00418E30: (True, 0, 0, V),
    0x0042A970: (True, 0, 0, PTR_OFFSET),
    0x0042AAB0: (True, 0, 0, PTR_OFFSET),
    0x0042AA80: (True, 0, 0, PTR_OFFSET),
    0x0042ABF0: (True, 0, 0, V),
    0x0042B4F0: (True, 0, 0, PTR_OFFSET),
    0x00443070: (True, 1, 4, U8),
    0x00443090: (True, 1, 4, U8),
    0x0044A421: (True, 0, 0, V),
    0x0044F900: (True, 0, 0, U8),
    0x00451CD8: (True, 0, 0, V),
    0x00451DAB: (True, 0, 0, V),
    0x00455FDF: (True, 0, 0, PTR_OFFSET),
    0x0045D415: (True, 1, 4, U32),
    0x0045F650: (True, 1, 4, V),
    0x0045F790: (True, 1, 4, U8),
    0x0045F7F0: (True, 1, 4, U32),
    0x0045F810: (True, 2, 8, V),
    0x00472BD0: (True, 1, 4, U8),
    0x00472BF0: (True, 1, 4, U8),
    0x00472C10: (True, 1, 4, U8),
    0x00472C30: (True, 1, 4, U8),
    0x00472C50: (True, 1, 4, U8),
    0x00480619: (False, 0, 0, U32),
    0x00451A93: (True, 0, 0, U32),
    0x00451AA4: (True, 0, 0, U32),
    0x00451C19: (True, 0, 0, U32),
    0x00453E97: (True, 0, 0, U32),
    0x0045F7B0: (True, 0, 0, U8),
    0x00472840: (True, 0, 0, U32),
    0x00472C70: (True, 0, 0, U8),
    0x00472C90: (True, 0, 0, U32),
    0x00472F30: (True, 0, 0, U32),
    0x00473140: (True, 0, 0, U32),
    0x0047C534: (True, 0, 0, U32),
    0x0047C545: (True, 0, 0, U32),
    0x0047C556: (True, 0, 0, U32),
    0x00418E50: (True, 0, 0, U16),
    0x00418E70: (True, 0, 0, U16),
    0x0042AA00: (True, 0, 0, U16),
    0x0042AA20: (True, 0, 0, U16),
    0x0042AC90: (True, 0, 0, U16),
    0x0042ACF0: (True, 0, 0, U16),
    0x0042AD10: (True, 0, 0, U16),
    0x0042AD70: (True, 0, 0, U16),
    0x0042ADD0: (True, 0, 0, U16),
    0x0042ADF0: (True, 0, 0, U16),
    0x0047FA78: (True, 1, 4, PTR_OFFSET),
    0x0047F9E2: (True, 3, 12, U32),
    0x0047FA40: (True, 3, 12, U32),
    0x0040E090: (True, 0, 0, U32),
    0x004112DF: (False, 0, 0, U32),
    0x0042AAD0: (True, 0, 0, PTR_OFFSET),
    0x0045F710: (True, 0, 0, PTR_OFFSET),
    0x0047EABA: (False, 1, 0, U32),
    0x0047F961: (False, 0, 0, U32),
    0x0047FB05: (False, 1, 0, U32),
    0x00480FF0: (False, 1, 0, U32),
    0x0047D1A5: (False, 2, 0, V),
    0x0047D1CA: (False, 1, 0, V),
    0x0047D1F1: (False, 3, 0, V),
    0x0047D239: (False, 3, 0, V),
    0x0047D281: (False, 4, 0, V),
    0x0047D308: (False, 2, 0, U32),
    0x0047D38D: (False, 3, 0, V),
    0x00483790: (False, 0, 0, V),
    0x0040B73E: (True, 2, 8, PTR_OFFSET),
    0x0040D28F: (True, 0, 0, U32),
    0x0040DB83: (True, 1, 4, U32),
    0x0041023C: (True, 0, 0, U32),
    0x00410910: (True, 0, 0, PTR_OFFSET),
    0x00461448: (True, 3, 12, U32),
    0x004624A4: (True, 2, 8, PTR_OFFSET),
    0x0047C260: (True, 0, 0, PTR_OFFSET),
    0x0047FAE7: (False, 0, 0, U32),
    0x0040FD82: (True, 1, 4, U8),
    0x0040E030: (True, 2, 8, PTR_ARGUMENT0),
    0x0043C548: (True, 3, 12, U32),
    0x0043C738: (True, 1, 4, U8),
    0x0043C7D6: (True, 0, 0, V),
    0x0043C975: (True, 0, 0, V),
    0x0045AA5C: (True, 4, 16, V),
    0x0045ADE5: (True, 7, 28, V),
    0x004150E7: (False, 1, 0, U32),
    0x00414EC4: (False, 1, 0, U32),
    0x00414F03: (False, 1, 0, U32),
    0x00455FFD: (False, 1, 0, U32),
    0x00415795: (False, 0, 0, U32),
    0x00415890: (False, 0, 0, U32),
    0x00415AD7: (False, 1, 0, U32),
    0x00415B0F: (False, 1, 0, U32),
    0x00415C67: (False, 1, 0, U32),
    0x0043B490: (True, 1, 4, PTR_ARGUMENT0),
    0x0045F830: (True, 1, 4, U32),
    0x0040FC1A: (True, 1, 4, V),
    0x0040FC66: (True, 1, 4, V),
    0x00426759: (True, 2, 8, V),
    0x0042AE60: (True, 2, 8, V),
    0x0042AE90: (True, 2, 8, V),
    0x0042AEC0: (True, 2, 8, V),
    0x0042B040: (True, 0, 0, V),
    0x004184B2: (True, 1, 4, U32),
    0x0043FF54: (True, 0, 0, U32),
    0x00474330: (True, 0, 0, U32),
    0x0041C390: (True, 0, 0, U32),
    0x0042787C: (False, 1, 0, U16),
    0x0045D3F4: (True, 1, 4, U32),
    0x0047FAB5: (False, 3, 0, U32),
    0x0047FC3C: (False, 1, 0, U32),
    0x004297A8: (False, 0, 0, V),
    0x00426886: (False, 1, 0, U32),
    0x0047FA89: (False, 3, 0, U32),
    0x0047FA9E: (False, 2, 0, U32),
    0x0047FAD0: (False, 2, 0, U8),
    0x0041A0A4: (True, 0, 0, U32),
    0x00426317: (True, 0, 0, U32),
    0x00426334: (True, 0, 0, U32),
    0x00426351: (True, 0, 0, U32),
    0x0042636E: (True, 0, 0, U32),
    0x0042638B: (True, 0, 0, U32),
    0x004263A8: (True, 0, 0, U32),
    0x00442669: (True, 1, 4, V),
    0x00455719: (True, 0, 0, V),
    0x00415C46: (False, 0, 0, U32),
    0x0041F690: (True, 0, 0, U32),
    0x0047FC5A: (False, 1, 0, U32),
    0x0047FC7D: (False, 2, 0, PTR_ARGUMENT0),
    0x0047FB13: (False, 1, 0, U32),
    0x0040B900: (False, 1, 0, V),
    0x0040B922: (False, 0, 0, U8),
    0x0047F677: (False, 6, 0, V),
    0x0047F6B7: (False, 6, 0, V),
    0x0047F6F7: (False, 7, 0, V),
    0x0047F740: (False, 7, 0, V),
    0x0047F7C2: (False, 7, 0, V),
    0x0047F83B: (False, 7, 0, V),
    0x0047F8AC: (False, 4, 0, V),
    0x0047F210: (False, 1, 0, V),
    0x0047F220: (False, 1, 0, V),
    0x0047F24B: (False, 1, 0, V),
    0x0047FEB5: (False, 3, 0, U32),
    0x0047FE3C: (False, 3, 0, U32),
    0x0047FE77: (False, 4, 0, U8),
    0x0047FEE2: (False, 7, 0, U32),
    0x00480061: (False, 5, 0, U32),
    0x00480138: (False, 3, 0, U32),
    0x0047FBF4: (False, 3, 0, PTR_ARGUMENT1),
    0x0047FB32: (False, 1, 0, U8),
    0x0047FCA0: (False, 2, 0, PTR_ARGUMENT0),
    0x0047FD40: (False, 1, 0, U32),
    0x0047FDA3: (False, 1, 0, U32),
    0x0047FDE2: (False, 1, 0, U32),
    0x0047FDFF: (False, 1, 0, U32),
    0x0047FCFD: (False, 3, 0, V),
    0x004819E0: (False, 3, 0, PTR_ARGUMENT0),
    0x0047F5F9: (False, 4, 0, V),
    0x0047F61D: (False, 5, 0, V),
    0x0047F649: (False, 6, 0, V),
    0x0047F794: (False, 6, 0, V),
    0x0047FBC3: (False, 3, 0, PTR_ARGUMENT1),
    0x004758D0: (False, 3, 0, PTR_ARGUMENT1),
    0x004807F0: (False, 3, 0, PTR_ARGUMENT0),
    0x0040EAB7: (True, 0, 0, PTR_OFFSET),
    0x004036E0: (False, 0, 0, V),
    0x004036EA: (False, 0, 0, V),
    0x0041FEB0: (False, 0, 0, V),
    0x0041FEBA: (False, 0, 0, V),
    0x00473160: (False, 0, 0, V),
    0x0047316A: (False, 0, 0, V),
    0x0040E480: (False, 0, 0, V),
    0x0040E48A: (False, 0, 0, V),
    0x0040EC84: (True, 1, 4, V),
    0x0040ECBC: (True, 1, 4, V),
    0x0040ED36: (True, 1, 4, V),
    0x00426F52: (False, 1, 0, V),
    0x00426BD5: (False, 0, 0, V),
    0x00426C32: (False, 0, 0, V),
    0x00462765: (True, 0, 0, PTR_OFFSET),
    0x0040E290: (True, 0, 0, PTR_OFFSET),
    0x00472820: (True, 0, 0, PTR_OFFSET),
    0x00463BAD: (True, 0, 0, PTR_OFFSET),
    0x00463322: (True, 0, 0, PTR_OFFSET),
    0x0040E250: (True, 0, 0, PTR_OFFSET),
    0x0040E210: (True, 0, 0, PTR_OFFSET),
    0x0040E410: (True, 0, 0, PTR_OFFSET),
    0x0040E3E0: (True, 0, 0, PTR_OFFSET),
    0x0040DF70: (True, 0, 0, PTR_OFFSET),
    0x0043E410: (True, 0, 0, PTR_OFFSET),
    0x00472940: (True, 0, 0, PTR_OFFSET),
    0x00472B40: (True, 0, 0, PTR_OFFSET),
    0x00472D40: (True, 0, 0, PTR_OFFSET),
    0x00472D80: (True, 0, 0, PTR_OFFSET),
    0x0041C3F0: (True, 0, 0, PTR_OFFSET),
    0x0047B3C0: (True, 0, 0, PTR_OFFSET),
    0x00472B60: (True, 1, 4, V),
    0x00403380: (False, 4, 0, V),
    0x00481600: (False, 0, 0, V),
    0x00481720: (False, 2, 0, V),
    0x00481750: (False, 2, 0, U32),
    0x00481000: (False, 1, 0, U32),
    0x0040E2C0: (True, 3, 12, V),
    0x0046DBFC: (True, 0, 0, V),
    0x00462987: (True, 3, 12, U32),
    0x0046EA3D: (True, 3, 12, U32),
    0x0046EB1A: (True, 3, 12, U32),
    0x0046EE94: (True, 3, 12, U32),
    0x0046CFC3: (False, 3, 0, U32),
    0x004031E8: (True, 1, 0, U32),
    0x00472ED0: (True, 0, 0, PTR_OFFSET),
    0x00472E90: (True, 0, 0, PTR_OFFSET),
    0x00473030: (True, 0, 0, PTR_OFFSET),
    0x00473060: (True, 0, 0, PTR_OFFSET),
    0x00475600: (True, 0, 0, PTR_OFFSET),
    0x00475810: (True, 0, 0, PTR_OFFSET),
    0x00475750: (True, 0, 0, PTR_OFFSET),
    0x00475770: (True, 0, 0, PTR_OFFSET),
    0x0040E0B0: (True, 0, 0, PTR_OFFSET),
    0x00462650: (True, 2, 8, U32),
    0x004269A5: (False, 2, 0, U16),
    0x00426EFE: (False, 1, 0, U16),
    0x0042702E: (False, 0, 0, U16),
    0x00426FF1: (False, 1, 0, U16),
    0x00479694: (False, 1, 0, U16),
    0x004796DC: (False, 1, 0, U32),
    0x0047980D: (False, 7, 0, U32),
    0x00482F90: (False, 3, 0, U32),
    0x00482F70: (False, 1, 0, U32),
    0x00482F20: (False, 1, 0, PTR_MODULE_OFFSET),
    0x00484DE0: (False, 1, 0, PTR_MODULE_OFFSET),
    0x0040AF14: (False, 1, 0, PTR_MODULE_OFFSET),
}


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def load_vectors(path):
    rows = []
    with Path(path).open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            address = int(row['address'], 16)
            if address not in CALL_SPECS:
                raise ValueError(f'no native call specification for {address:08X}')
            rows.append({
                'case': row['case'],
                'address': address,
                'argument0': int(row.get('argument0') or '0', 16),
                'argument1': int(row.get('argument1') or '0', 16),
                'argument2': int(row.get('argument2') or '0', 16),
                'argument3': int(row.get('argument3') or '0', 16),
                'argument4': int(row.get('argument4') or '0', 16),
                'argument5': int(row.get('argument5') or '0', 16),
                'argument6': int(row.get('argument6') or '0', 16),
                'object_pointer_offset': int(
                    row.get('object_pointer_offset') or '0', 16),
                'object_pointer_size': int(
                    row.get('object_pointer_size') or '0', 16),
                'argument_buffer_sizes': [
                    int(row.get('argument%d_buffer_size' % index) or '0', 16)
                    for index in range(7)
                ],
                'object_edit_enabled': int(
                    row.get('object_edit_enabled') or '0', 16),
                'object_edit_offset': int(
                    row.get('object_edit_offset') or '0', 16),
                'object_edit_value': int(
                    row.get('object_edit_value') or '0', 16),
                'global_edit_address': int(
                    row.get('global_edit_address') or '0', 16),
                'global_edit_value': int(
                    row.get('global_edit_value') or '0', 16),
                'object_edit2_enabled': int(
                    row.get('object_edit2_enabled') or '0', 16),
                'object_edit2_offset': int(
                    row.get('object_edit2_offset') or '0', 16),
                'object_edit2_value': int(
                    row.get('object_edit2_value') or '0', 16),
                'object_pointer_edit_enabled': int(
                    row.get('object_pointer_edit_enabled') or '0', 16),
                'object_pointer_edit_offset': int(
                    row.get('object_pointer_edit_offset') or '0', 16),
                'object_pointer_edit_value': int(
                    row.get('object_pointer_edit_value') or '0', 16),
                'argument_edit_enabled': [
                    int(row.get('argument%d_edit_enabled' % index) or '0', 16)
                    for index in range(7)
                ],
                'argument_edit_offset': [
                    int(row.get('argument%d_edit_offset' % index) or '0', 16)
                    for index in range(7)
                ],
                'argument_edit_value': [
                    int(row.get('argument%d_edit_value' % index) or '0', 16)
                    for index in range(7)
                ],
                'argument0_indirect_target': int(
                    row.get('argument0_indirect_target') or '0', 16),
                'argument1_indirect_argument0_offset': int(
                    row.get('argument1_indirect_argument0_offset') or '0', 16),
                'argument1_zero_offset': int(
                    row.get('argument1_zero_offset') or '0', 16),
                'argument_buffer_edits': row.get('argument_buffer_edits') or '',
                'object_bytes': row.get('object_bytes') or '',
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def load_reference_image():
    data = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in data['modules']:
        if module['file'] == 'Ekd5.exe':
            return module
    raise ValueError('Ekd5.exe is absent from the reference manifest')


FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const specs = __SPECS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);

  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const optionalHeader = ntHeaders.add(20);
  const importDirectory = optionalHeader.add(0x60 + 8);
  const importRva = importDirectory.readU32();
  if (importRva === 0) throw new Error('Ekd5.exe has no import directory');

  for (let descriptor = moduleBase.add(importRva); ; descriptor = descriptor.add(20)) {
    const nameRva = descriptor.add(12).readU32();
    if (nameRva === 0) break;
    const dllName = moduleBase.add(nameRva).readUtf8String().toLowerCase();
    if (dllName !== 'winmm.dll' && dllName !== 'koeicda.dll') continue;

    const lookupRva = descriptor.readU32();
    const firstThunkRva = descriptor.add(16).readU32();
    const lookup = moduleBase.add(lookupRva !== 0 ? lookupRva : firstThunkRva);
    const iat = moduleBase.add(firstThunkRva);
    for (let index = 0; ; index += 1) {
      const thunk = lookup.add(index * 4).readU32();
      if (thunk === 0) break;
      let replacement = noAudio;
      if (dllName === 'winmm.dll') {
        if ((thunk & 0x80000000) !== 0) {
          throw new Error('unexpected WINMM ordinal import');
        }
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

muteNativeAudioImports();

function makeWrapper(address, thiscall, argc, calleeCleanup, resultKind) {
  const trampoline = Memory.alloc(32);
  keepAlive.push(trampoline);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = argc - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x0C + index * 4);
  }
  if (thiscall) code.push(0x8B, 0x4D, 0x08);
  const callOffset = code.length;
  code.push(0xE8, 0, 0, 0, 0);
  const nextOffset = code.length;
  const wrapperCleanup = argc * 4 - calleeCleanup;
  if (wrapperCleanup !== 0) {
    if (wrapperCleanup > 0x7F) throw new Error('wrapper cleanup is too large');
    code.push(0x83, 0xC4, wrapperCleanup);
  }
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length, cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(address - 0x400000);
  trampoline.add(callOffset + 1).writeS32(
      target.sub(trampoline.add(nextOffset)).toInt32());
  const wrapper = new NativeFunction(
      trampoline, resultKind === 11 ? 'uint64' : 'uint32',
      ['pointer', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32', 'uint32',
       'uint32']);
  keepAlive.push(wrapper);
  return wrapper;
}

function makeThiscallCallbackWrapper(callback, externalArguments) {
  if (externalArguments < 0 || externalArguments > 0x1F) {
    throw new Error('unsupported thiscall callback arity');
  }
  const code = [0x55, 0x89, 0xE5];
  for (let index = externalArguments - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0x51, 0xB8, 0, 0, 0, 0, 0xFF, 0xD0,
            0x83, 0xC4, (externalArguments + 1) * 4, 0xC9);
  if (externalArguments === 0) code.push(0xC3);
  else code.push(0xC2, 0, 0);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(5 + externalArguments * 3).writePointer(callback);
  if (externalArguments !== 0)
    stub.add(code.length - 2).writeU16(externalArguments * 4);
  keepAlive.push(stub);
  return stub;
}

function makeCdeclCallbackWrapper(callback, argumentCount) {
  const code = [0x55, 0x89, 0xE5];
  for (let index = argumentCount - 1; index >= 0; index--) {
    code.push(0xFF, 0x75, 0x08 + index * 4);
  }
  code.push(0xB8, 0, 0, 0, 0, 0xFF, 0xD0);
  code.push(0x83, 0xC4, argumentCount * 4, 0xC9, 0xC3);
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(3 + argumentCount * 3 + 1).writePointer(callback);
  keepAlive.push(stub);
  return stub;
}

for (const [address, spec] of Object.entries(specs)) {
  spec.push(makeWrapper(Number(address), spec[0], spec[1], spec[2], spec[3]));
}

let actionScore4072BD = 0;
const actionScoreWrapperAddress4072BD =
    moduleBase.add(0x4072BD - 0x400000);
const actionScoreWrapperOriginal4072BD =
    actionScoreWrapperAddress4072BD.readByteArray(0x3F);
const actionScoreCallback4072BD = new NativeCallback(
    (record, classCode) => {
      record.add(0x28).writeU8(actionScore4072BD & 0xFF);
      record.add(0x29).writeU8(record.add(0x29).readU8() + 1);
      return actionScore4072BD & 0xFF;
    },
    'uint', ['pointer', 'uint'], 'mscdecl');
keepAlive.push(actionScoreCallback4072BD);
const actionScoreReplacement4072BD =
    makeThiscallCallbackWrapper(actionScoreCallback4072BD, 1);

const actionValueInput43C548 = Memory.alloc(0x18);
function makeConstantReaderWrapper43C548(scratch) {
  const code = [0xA1, 0, 0, 0, 0, 0xC3];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(1).writePointer(scratch);
  keepAlive.push(stub);
  return stub;
}
function makeRandomReaderWrapper43C548(random200, random6) {
  const code = [
    0x8B, 0x44, 0x24, 0x04,
    0x3D, 0xC8, 0x00, 0x00, 0x00,
    0x74, 0x08,
    0x83, 0xF8, 0x06,
    0x74, 0x09,
    0x31, 0xC0,
    0xC3,
    0xA1, 0, 0, 0, 0,
    0xC3,
    0xA1, 0, 0, 0, 0,
    0xC3,
  ];
  const stub = Memory.alloc(code.length);
  Memory.patchCode(stub, code.length, cursor => cursor.writeByteArray(code));
  stub.add(20).writePointer(random200);
  stub.add(26).writePointer(random6);
  keepAlive.push(stub);
  return stub;
}
const actionValueReplacements43C548 = [
  [0x43F5E3, makeConstantReaderWrapper43C548(actionValueInput43C548.add(0))],
  [0x43F67F, makeConstantReaderWrapper43C548(actionValueInput43C548.add(4))],
  [0x40721B, makeConstantReaderWrapper43C548(actionValueInput43C548.add(8))],
  [0x40724A, makeConstantReaderWrapper43C548(actionValueInput43C548.add(12))],
  [0x425AD0, makeConstantReaderWrapper43C548(actionValueInput43C548.add(16))],
  [0x47FB13, makeRandomReaderWrapper43C548(
      actionValueInput43C548.add(20),
      actionValueInput43C548.add(24))],
];
let actionValuePatchesInstalled43C548 = false;
let actionAvailabilityEvents43C738 = '';
const actionAvailabilityInput43C738 = {
  marker: 0,
  selectorCalls: 0,
  selectorFirst: 0,
  selectorSecond: 0,
};
const actionAvailabilityMarkerCallback43C738 = new NativeCallback(
    () => {
      actionAvailabilityEvents43C738 += 'm';
      return actionAvailabilityInput43C738.marker >>> 0;
    }, 'uint', ['pointer', 'int'], 'mscdecl');
const actionAvailabilitySelectorCallback43C738 = new NativeCallback(
    () => {
      actionAvailabilityEvents43C738 += 's';
      return actionAvailabilityInput43C738.selectorCalls++ === 0
          ? actionAvailabilityInput43C738.selectorFirst
          : actionAvailabilityInput43C738.selectorSecond;
    }, 'uint', ['pointer', 'uint'], 'mscdecl');
const actionAvailabilitySubtractCallback43C738 = new NativeCallback(
    (first, second) => {
      actionAvailabilityEvents43C738 += 'u';
      const lhs = first & 0xFF;
      const rhs = second & 0xFF;
      return lhs > rhs ? (lhs - rhs) >>> 0 : 0;
    }, 'uint', ['uint', 'uint'], 'mscdecl');
keepAlive.push(
    actionAvailabilityMarkerCallback43C738,
    actionAvailabilitySelectorCallback43C738,
    actionAvailabilitySubtractCallback43C738);
const actionAvailabilityReplacements43C738 = [
  [0x407A09, makeThiscallCallbackWrapper(
      actionAvailabilityMarkerCallback43C738, 1)],
  [0x41DEF0, makeThiscallCallbackWrapper(
      actionAvailabilitySelectorCallback43C738, 1)],
  [0x47FAD0, makeCdeclCallbackWrapper(
      actionAvailabilitySubtractCallback43C738, 2)],
];
let actionAvailabilityPatchesInstalled43C738 = false;

let actionAvailabilityEvents43C7D6 = '';
const actionAvailabilityInput43C7D6 = {
  special: 0,
  value: 0,
  randomMask: 0,
  randomCalls: 0,
};
const actionAvailabilitySpecialCallback43C7D6 = new NativeCallback(
    () => {
      actionAvailabilityEvents43C7D6 +=
          `s=${actionAvailabilityInput43C7D6.special};`;
      return actionAvailabilityInput43C7D6.special >>> 0;
    }, 'uint', ['pointer'], 'mscdecl');
const actionAvailabilityValueCallback43C7D6 = new NativeCallback(
    (_, branch) => {
      actionAvailabilityEvents43C7D6 += `a=${branch};`;
      return actionAvailabilityInput43C7D6.value >>> 0;
    }, 'uint', ['pointer', 'uint'], 'mscdecl');
const actionAvailabilityRandomCallback43C7D6 = new NativeCallback(
    threshold => {
      actionAvailabilityEvents43C7D6 += `r=${threshold};`;
      const call = actionAvailabilityInput43C7D6.randomCalls++;
      return (actionAvailabilityInput43C7D6.randomMask >> call) & 1;
    }, 'uint', ['uint'], 'mscdecl');
const actionAvailabilitySubtractCallback43C7D6 = new NativeCallback(
    (first, second) => {
      actionAvailabilityEvents43C7D6 += `u=${first},${second};`;
      const lhs = first & 0xFF;
      const rhs = second & 0xFF;
      return lhs > rhs ? (lhs - rhs) >>> 0 : 0;
    }, 'uint', ['uint', 'uint'], 'mscdecl');
const actionAvailabilityUpdateCallback43C7D6 = new NativeCallback(
    (_, unit, group, code, enabled) => {
      actionAvailabilityEvents43C7D6 +=
          `o=${unit},${group},${code},${enabled};`;
      return 0;
    }, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(
    actionAvailabilitySpecialCallback43C7D6,
    actionAvailabilityValueCallback43C7D6,
    actionAvailabilityRandomCallback43C7D6,
    actionAvailabilitySubtractCallback43C7D6,
    actionAvailabilityUpdateCallback43C7D6);
const actionAvailabilityReplacements43C7D6 = [
  [0x43D108, makeThiscallCallbackWrapper(
      actionAvailabilitySpecialCallback43C7D6, 0)],
  [0x43C738, makeThiscallCallbackWrapper(
      actionAvailabilityValueCallback43C7D6, 1)],
  [0x47FB32, makeCdeclCallbackWrapper(
      actionAvailabilityRandomCallback43C7D6, 1)],
  [0x47FAD0, makeCdeclCallbackWrapper(
      actionAvailabilitySubtractCallback43C7D6, 2)],
  [0x45AA5C, makeThiscallCallbackWrapper(
      actionAvailabilityUpdateCallback43C7D6, 4)],
];
let actionAvailabilityPatchesInstalled43C7D6 = false;

let actionAvailabilityEvents43C975 = '';
const actionAvailabilityInput43C975 = {
  low: 0,
  high: 0,
  randomMask: 0,
  randomCalls: 0,
};
const actionAvailabilityValueCallback43C975 = new NativeCallback(
    (_, branch) => {
      actionAvailabilityEvents43C975 += `a=${branch};`;
      return branch === 0 ? actionAvailabilityInput43C975.low
                          : actionAvailabilityInput43C975.high;
    }, 'uint', ['pointer', 'uint'], 'mscdecl');
const actionAvailabilityRandomCallback43C975 = new NativeCallback(
    threshold => {
      actionAvailabilityEvents43C975 += `r=${threshold};`;
      const call = actionAvailabilityInput43C975.randomCalls++;
      return (actionAvailabilityInput43C975.randomMask >> call) & 1;
    }, 'uint', ['uint'], 'mscdecl');
const actionAvailabilityUpdateCallback43C975 = new NativeCallback(
    (_, unit, group, code, enabled) => {
      actionAvailabilityEvents43C975 +=
          `o=${unit},${group},${code},${enabled};`;
      return 0;
    }, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(
    actionAvailabilityValueCallback43C975,
    actionAvailabilityRandomCallback43C975,
    actionAvailabilityUpdateCallback43C975);
const actionAvailabilityReplacements43C975 = [
  [0x43C738, makeThiscallCallbackWrapper(
      actionAvailabilityValueCallback43C975, 1)],
  [0x47FB32, makeCdeclCallbackWrapper(
      actionAvailabilityRandomCallback43C975, 1)],
  [0x45AA5C, makeThiscallCallbackWrapper(
      actionAvailabilityUpdateCallback43C975, 4)],
];
let actionAvailabilityPatchesInstalled43C975 = false;

let actionCommandEvents45AA5C = '';
const actionCommandPrepareCallback45AA5C = new NativeCallback(
    (unit, command, value) => {
      actionCommandEvents45AA5C +=
          `p=${unit & 0xFF},${command & 0xFF},${value & 0xFF};`;
      return 0;
    }, 'uint', ['uint', 'uint', 'uint'], 'mscdecl');
const actionCommandRefreshCallback45AA5C = new NativeCallback(
    record => {
      const offset = record.sub(
          moduleBase.add(0x4B2C50 - 0x400000)).toUInt32();
      actionCommandEvents45AA5C += `f=${Math.floor(offset / 0x24)};`;
      return 0;
    }, 'uint', ['pointer'], 'mscdecl');
const actionCommandPostCallback45AA5C = new NativeCallback(
    actionIndex => {
      actionCommandEvents45AA5C += `q=${actionIndex};`;
      return 0;
    }, 'uint', ['uint'], 'mscdecl');
keepAlive.push(
    actionCommandPrepareCallback45AA5C,
    actionCommandRefreshCallback45AA5C,
    actionCommandPostCallback45AA5C);
const actionCommandReplacements45AA5C = [
  [0x43E69F, makeCdeclCallbackWrapper(
      actionCommandPrepareCallback45AA5C, 3)],
  [0x43FCC9, makeThiscallCallbackWrapper(
      actionCommandRefreshCallback45AA5C, 0)],
  [0x479A01, makeCdeclCallbackWrapper(
      actionCommandPostCallback45AA5C, 1)],
];
let actionCommandPatchesInstalled45AA5C = false;
let actionAreaEvents45ADE5 = '';
let actionAreaScenario45ADE5 = 0;
const actionAreaOccupantCallback45ADE5 = new NativeCallback(
    coordinates => {
      const x = coordinates.readU8();
      const y = coordinates.add(1).readU8();
      let unit = 0xFF;
      switch (actionAreaScenario45ADE5 & 0xFF) {
        case 0: break;
        case 1: unit = 1; break;
        case 2: unit = 5; break;
        case 3: unit = 2; break;
        case 4: unit = 3; break;
        case 5: unit = 4; break;
        case 6: unit = 0; break;
        case 7:
          unit = x === 1 && y === 0 ? 5 : 1 + ((x + y) % 4);
          break;
        default: break;
      }
      actionAreaEvents45ADE5 += `o=${x},${y},${unit};`;
      return unit;
    }, 'uint', ['pointer'], 'mscdecl');
const actionAreaApplyCallback45ADE5 = new NativeCallback(
    (receiver, identity, command, value, prepareVisual) => {
      actionAreaEvents45ADE5 +=
          `a=${identity},${command & 0xFF},${value & 0xFF},${prepareVisual};`;
      return 0;
    }, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
keepAlive.push(actionAreaOccupantCallback45ADE5,
               actionAreaApplyCallback45ADE5);
const actionAreaReplacements45ADE5 = [
  [0x435884, makeCdeclCallbackWrapper(
      actionAreaOccupantCallback45ADE5, 1)],
  [0x45AA5C, makeThiscallCallbackWrapper(
      actionAreaApplyCallback45ADE5, 4)],
];
let actionAreaPatchesInstalled45ADE5 = false;

let actionDispatchEvents4150E7 = '';
let actionHandlerEvents41 = '';
const actionHandlerDelayCallback41 = new NativeCallback(
    amount => {
      actionHandlerEvents41 += `w=${amount >>> 0};`;
      return 0;
    }, 'int', ['int'], 'mscdecl');
const actionHandlerResetCallback41 = new NativeCallback(
    () => {
      actionHandlerEvents41 += 'r;';
      return 0;
    }, 'int', [], 'mscdecl');
keepAlive.push(actionHandlerDelayCallback41, actionHandlerResetCallback41);
const actionHandlerDelayReplacement41 =
    makeCdeclCallbackWrapper(actionHandlerDelayCallback41, 1);
const actionHandlerResetReplacement41 =
    makeCdeclCallbackWrapper(actionHandlerResetCallback41, 0);

const actionDispatchInput4150E7 = {
  validation: 0,
  configuration: 0,
  identity: 0,
};
const actionDispatchValidationCallback4150E7 = new NativeCallback(
    holder => {
      actionDispatchEvents4150E7 +=
          holder.equals(ptr('0x4b5df0')) ? 'v;' : 'v!;';
      return actionDispatchInput4150E7.validation >>> 0;
    }, 'uint', ['pointer'], 'mscdecl');
const actionDispatchConfigurationCallback4150E7 = new NativeCallback(
    _ => {
      actionDispatchEvents4150E7 += 'c;';
      return actionDispatchInput4150E7.configuration >>> 0;
    }, 'uint', ['pointer'], 'mscdecl');
const actionDispatchIdentityCallback4150E7 = new NativeCallback(
    _ => {
      actionDispatchEvents4150E7 += 'i;';
      return actionDispatchInput4150E7.identity >>> 0;
    }, 'uint', ['pointer'], 'mscdecl');
const actionDispatchDirectCallback4150E7 = new NativeCallback(
    (receiver, identity, command, value, prepareVisual) => {
      actionDispatchEvents4150E7 +=
          receiver.equals(ptr('0x4b5df0')) ? 'd' : 'd!';
      actionDispatchEvents4150E7 +=
          `=${identity},${command & 0xFF},${value & 0xFF},` +
          `${prepareVisual};`;
      return 0;
    }, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint'], 'mscdecl');
const actionDispatchPostCallback4150E7 = new NativeCallback(
    actionIndex => {
      actionDispatchEvents4150E7 += `q=${actionIndex};`;
      return 0;
    }, 'uint', ['uint'], 'mscdecl');
const actionDispatchAreaCallback4150E7 = new NativeCallback(
    (receiver, xBegin, yBegin, xEnd, yEnd, actionGroup, command, value) => {
      actionDispatchEvents4150E7 +=
          (receiver.equals(ptr('0x4b5df0')) ? 'a=' : 'a!=') +
          `${xBegin & 0xFF},${yBegin & 0xFF},${xEnd & 0xFF},` +
          `${yEnd & 0xFF},${actionGroup & 0xFF},${command & 0xFF},` +
          `${value & 0xFF};`;
      return 0;
    }, 'uint', ['pointer', 'uint', 'uint', 'uint', 'uint', 'uint',
                'uint', 'uint'], 'mscdecl');
keepAlive.push(
    actionDispatchValidationCallback4150E7,
    actionDispatchConfigurationCallback4150E7,
    actionDispatchIdentityCallback4150E7,
    actionDispatchDirectCallback4150E7,
    actionDispatchPostCallback4150E7,
    actionDispatchAreaCallback4150E7);
const actionDispatchReplacements4150E7 = [
  [0x45602B, makeThiscallCallbackWrapper(
      actionDispatchValidationCallback4150E7, 0)],
  [0x418C90, makeThiscallCallbackWrapper(
      actionDispatchConfigurationCallback4150E7, 0)],
  [0x45F670, makeThiscallCallbackWrapper(
      actionDispatchIdentityCallback4150E7, 0)],
  [0x45AA5C, makeThiscallCallbackWrapper(
      actionDispatchDirectCallback4150E7, 4)],
  [0x479A01, makeCdeclCallbackWrapper(
      actionDispatchPostCallback4150E7, 1)],
  [0x45ADE5, makeThiscallCallbackWrapper(
      actionDispatchAreaCallback4150E7, 7)],
];

const relativeJumpOriginals43C548 = new Map();
function installRelativeJump43C548(target, replacement) {
  const key = target.toString();
  if (!relativeJumpOriginals43C548.has(key))
    relativeJumpOriginals43C548.set(key, target.readByteArray(5));
  const displacement = replacement.sub(target.add(5));
  const signedDisplacement = displacement.toInt32();
  if (!target.add(5).add(signedDisplacement).equals(replacement))
    throw new Error('hook jump out of range');
  Memory.patchCode(target, 5, cursor => cursor.writeByteArray([
    0xE9, 0, 0, 0, 0,
  ]));
  target.add(1).writeS32(signedDisplacement);
}

function restoreRelativeJump43C548(target) {
  const key = target.toString();
  const original = relativeJumpOriginals43C548.get(key);
  if (original === undefined) return;
  Memory.patchCode(target, 5, cursor => cursor.writeByteArray(original));
  relativeJumpOriginals43C548.delete(key);
}

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

let paletteGroupInitialized = false;

function seedGameStatus(vector) {
  if (vector.address !== 0x426F52 && vector.address !== 0x426BD5 &&
      vector.address !== 0x426C32 && vector.address !== 0x413652 &&
      vector.address !== 0x427040 && vector.address !== 0x426FF1 &&
      vector.address !== 0x427E77 && vector.address !== 0x427C37) return;
  const state = moduleBase.add(0x49EFB0 - 0x400000);
  const ages = moduleBase.add(0x498060 - 0x400000);
  const objects = moduleBase.add(0x49CF68 - 0x400000);
  for (let index = 0; index < 15; index++) {
    state.add(index).writeU8(0xFF);
    ages.add(index).writeU8(0);
  }
  for (let index = 0; index < 0x2000; index++) objects.add(index).writeU8(0);
  moduleBase.add(0x49CEE4 - 0x400000).writeU16(0xFFFF);

  if (vector.address === 0x427E77) {
    for (let index = 0; index < 0x80; index++) {
      let value = 0;
      if (vector.argument1 === 1 &&
          (index === 0 || index === 1 || index === 63 || index === 127)) {
        value = 0x8001;
      } else if (vector.argument1 === 2) {
        value = 0x8001;
      } else if (vector.argument1 === 3 && (index & 1) === 0) {
        value = 0x8003;
      }
      objects.add(index * 0x40 + 0x28).writeU16(value);
    }
    if (vector.argument1 === 1) {
      objects.add(2 * 0x40 + 0x28).writeU16(0x8000);
      objects.add(3 * 0x40 + 0x28).writeU16(0x0001);
      objects.add(4 * 0x40 + 0x28).writeU16(0x8004);
    }
    return;
  }

  if (vector.address === 0x427C37) {
    const triangle = moduleBase.add(0x498080 - 0x400000);
    for (let index = 0; index < 10000; index++) {
      triangle.add(index * 2).writeU16(
          (index * 37 + 0x1234) & 0xffff);
    }
    if (vector.argument1 === 1) {
      const fields = [
        [3, 2, 0x0012], [4, 1, 0xfff8],
        [3, 2, 0x004b], [0, 0, 0x0101]];
      for (let index = 0; index < fields.length; index++) {
        const object = objects.add(index * 0x40);
        object.add(0x04).writeU16(fields[index][0]);
        object.add(0x06).writeU16(fields[index][1]);
        object.add(0x08).writeU16(fields[index][2]);
        object.add(0x26).writeU16(0);
      }
      const selected = moduleBase.add(0x49EFC0 - 0x400000);
      for (const [index, offset] of [
          [0, 0x0000], [1, 0x00C0], [2, 0x0040], [3, 0x0080]]) {
        selected.add(index * 4).writePointer(objects.add(offset));
      }
      moduleBase.add(0x498074 - 0x400000).writeU16(4);
    } else {
      moduleBase.add(0x498074 - 0x400000).writeU16(0);
    }
    return;
  }

  if (vector.address === 0x426F52) {
    if (vector.argument1 === 1) {
      for (let index = 0; index < 15; index++) {
        state.add(index).writeU8(index);
        ages.add(index).writeU8(index * 17);
      }
      state.add(2).writeU8(0xFF);
      state.add(7).writeU8(0xFF);
      ages.add(1).writeU8(0xFF);
      ages.add(5).writeU8(0xFE);
    } else if (vector.argument1 >= 2) {
      for (let index = 0; index < 15; index++) {
        state.add(index).writeU8(0);
        ages.add(index).writeU8(0xFF);
      }
    }
    return;
  }

  if (vector.address === 0x427040) {
    for (let index = 0; index < 15; index++) {
      state.add(index).writeU8(index + 1);
      ages.add(index).writeU8(index * 9 + 1);
    }
    if (vector.argument0 === 1) {
      for (let index = 0; index < 15; index++) ages.add(index).writeU8(50);
    } else if (vector.argument0 === 2) {
      ages.add(3).writeU8(200);
      ages.add(11).writeU8(200);
    } else if (vector.argument0 === 3) {
      state.add(14).writeU8(0xFF);
      ages.add(14).writeU8(0xFF);
    } else if (vector.argument0 === 4) {
      for (let index = 0; index < 15; index++) {
        state.add(index).writeU8(0xFF);
        ages.add(index).writeU8(200);
      }
      state.add(5).writeU8(0);
      ages.add(5).writeU8(7);
    }
    return;
  }

  if (vector.address === 0x426FF1 && vector.argument1 === 1) {
    for (let index = 0; index < 15; index++) {
      state.add(index).writeU8(0xFF);
      ages.add(index).writeU8(index * 9 + 1);
    }
    return;
  }

  for (let index = 0; index < 15; index++) {
    state.add(index).writeU8(index * 7 + 3);
    ages.add(index).writeU8(index * 9 + 1);
  }
  for (let index = 0; index < 0x2000; index++) {
    objects.add(index).writeU8(index * 13 + 5);
  }
  moduleBase.add(0x49CEE4 - 0x400000).writeU16(0x1234);
}

function seedWrapperGlobalState(vector) {
  const address = vector.address;
  const ranges = {
    0x42B401: [0x4AC538, 4],
    0x42B440: [0x4AC640, 4],
    0x42B422: [0x4AC538, 4],
    0x42B461: [0x4AC640, 4],
    0x42B4A0: [0x4AE4BC, 4],
    0x47435F: [0x4B69B8, 0x24],
    0x45F89E: [0x4B6028, 0x0C],
    0x41957F: [0x496F38, 0x11],
    0x41EF4F: [0x497A78, 0x18],
    0x41F838: [0x497A78, 0x18],
    0x41EF8E: [0x497AA0, 0x40],
    0x425B7F: [0x497FB0, 0x40],
    0x449CD2: [0x4B3D08, 0x12],
    0x414EC4: [0x4B3D08, 0x12],
    0x414F03: [0x4B3D08, 0x12],
    0x455FFD: [0x4B3D08, 0x12],
    0x415795: [0x4B3D08, 0x12],
    0x415890: [0x4B3D08, 0x12],
    0x415AD7: [0x4B3D08, 0x12],
    0x415B0F: [0x4B3D08, 0x12],
    0x415C67: [0x4B3D08, 0x12],
  };
  const range = ranges[address];
  if (range) {
    for (let index = 0; index < range[1]; index++) {
      moduleBase.add(range[0] - 0x400000 + index)
          .writeU8((index * 13 + 0x41) & 0xFF);
    }
  }
  if ([0x414EC4, 0x414F03, 0x455FFD, 0x415795, 0x415890,
       0x415AD7, 0x415B0F, 0x415C67].includes(address)) {
    for (let index = 0; index < 0x30; index++) {
      moduleBase.add(0x4B0770 - 0x400000 + index)
          .writeU8((index * 13 + 0x41) & 0xFF);
    }
  }
  if (address === 0x4143AE) {
    moduleBase.add(0x4B0772 - 0x400000)
        .writeU16(vector.argument0 & 0xFFFF);
    moduleBase.add(0x4AC63C - 0x400000)
        .writeU8(vector.argument1 & 0xFF);
  }
}

function seedRegisteredLookup(count, mode) {
  for (let index = 0; index < 10; index++) {
    const base = 0x48F348 + index * 12;
    moduleBase.add(base - 0x400000).writeU32(0x100 + index);
    moduleBase.add(base + 4 - 0x400000).writeU32(0x200 + index);
    moduleBase.add(base + 8 - 0x400000).writeU32(0x400 + index);
  }
  if (mode === 1) {
    moduleBase.add(0x48F348 + 5 * 12 - 0x400000).writeU32(0x102);
    moduleBase.add(0x48F348 + 6 * 12 + 4 - 0x400000).writeU32(0x203);
  }
  moduleBase.add(0x48F3C8 - 0x400000).writeU32(count);
}

function snapshot(vector, invokeFunction = true) {
  const spec = specs[vector.address];
  if (!spec) throw new Error('missing native wrapper');
  seedGameStatus(vector);
  seedWrapperGlobalState(vector);
  if (!paletteGroupInitialized && vector.case.startsWith('palette-')) {
    for (let address = 0x4BD060; address < 0x4BD120; address += 4) {
      moduleBase.add(address - 0x400000).writeU32(0);
    }
    moduleBase.add(0x4BD760 - 0x400000).writeU32(0);
    paletteGroupInitialized = true;
  }
  const object = Memory.alloc(__OBJECT_SIZE__);
  const pattern = [];
  for (let index = 0; index < __OBJECT_SIZE__; index++) pattern.push((index * 7 + 3) & 0xFF);
  object.writeByteArray(pattern);
  if (vector.address === 0x40B890 || vector.address === 0x4096F2) {
    object.writeByteArray(new Uint8Array(__OBJECT_SIZE__));
  }
  if (vector.address === 0x43C7D6) {
    object.add(0).writeU32(vector.argument0);
    object.add(0x0C).writeU8(vector.argument1 & 0xFF);
    object.add(0x1E).writeU8((vector.argument1 >>> 8) & 0xFF);
  }
  if (vector.address === 0x43C975) {
    object.add(0).writeU32(vector.argument0);
    object.add(0x0C).writeU8(vector.argument2 >>> 24);
    for (let slot = 0; slot < 6; slot++) {
      object.add(0x18 + slot).writeU8(
          (vector.argument1 >>> (slot * 4)) & 0x0F);
    }
  }
  if (vector.address === 0x45AA5C) {
    const unitIdentity = vector.argument0 & 0xFFFF;
    const records = moduleBase.add(0x4B2C50 - 0x400000);
    records.writeByteArray(new Uint8Array(0x73 * 0x24));
    if (unitIdentity !== 0x777) {
      const record = records.add(3 * 0x24);
      record.writeU32(unitIdentity);
      record.add(0x0C).writeU8((vector.argument0 >>> 16) & 0xFF);
      for (let slot = 0; slot < 6; slot++) {
        record.add(0x18 + slot).writeU8(0x11 + slot);
      }
      record.add(0x10).writeU32(20);
      record.add(0x14).writeU32(30);
      record.add(0x1E).writeU8(0x30);
    }
    moduleBase.add(0x4A1B68 - 0x400000 + 5 * 0x48)
        .writeByteArray(new Uint8Array(0x48));
  }
  if (vector.address === 0x45ADE5) {
    const records = moduleBase.add(0x4B2C50 - 0x400000);
    records.writeByteArray(new Uint8Array(0x73 * 0x24));
    const setRecord = (index, identity, configuration, actionState) => {
      const record = records.add(index * 0x24);
      record.writeU32(identity);
      record.add(0x05).writeU8(actionState);
      record.add(0x0C).writeU8(configuration);
    };
    setRecord(0, 0x100, 2, 4);
    setRecord(1, 0x101, 2, 0);
    setRecord(2, 0x102, 2, 1);
    setRecord(3, 0x103, 2, 2);
    setRecord(4, 0x104, 2, 3);
    setRecord(5, 0x105, 1, 0);
  }
  if (vector.address === 0x4796DC) {
    const records = moduleBase.add(0x4B2C50 - 0x400000);
    records.writeByteArray(new Uint8Array(0x73 * 0x24));
    const setIdentity = (index, value) => {
      records.add(index * 0x24).writeU32(value);
    };
    if (vector.argument1 === 1) {
      setIdentity(vector.argument2, vector.argument0);
    } else if (vector.argument1 === 2) {
      setIdentity(5, vector.argument0);
      setIdentity(9, vector.argument0);
    } else if (vector.argument1 === 3) {
      setIdentity(0x72, 0xFFFFFFFE);
    }
  }
  if (vector.object_edit_enabled !== 0) {
    object.add(vector.object_edit_offset).writeU32(vector.object_edit_value);
  }
  if (vector.object_edit2_enabled !== 0) {
    object.add(vector.object_edit2_offset).writeU32(vector.object_edit2_value);
  }
  if (vector.address === 0x40FBA9) {
    object.add(0x04).writeU32(0);
    object.add(0x30).writeU32(0);
  }
  if (vector.address === 0x472B60) {
    const vtable = Memory.alloc(0x40);
    const stub = Memory.alloc(Process.pageSize);
    stub.writeByteArray([0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x38,
                         0xC2, 0x04, 0x00]);
    Memory.protect(stub, Process.pageSize, 'rwx');
    vtable.add(0x38).writePointer(stub);
    object.writePointer(vtable);
  }
  if (vector.address === 0x40E2C0) {
    const vtable = Memory.alloc(0x40);
    const stub = Memory.alloc(Process.pageSize);
    stub.writeByteArray([0x8B, 0x44, 0x24, 0x04,
                         0x03, 0x44, 0x24, 0x08,
                         0x03, 0x44, 0x24, 0x0C,
                         0x89, 0x41, 0x40, 0xC2, 0x0C, 0x00]);
    Memory.protect(stub, Process.pageSize, 'rwx');
    vtable.add(0x04).writePointer(stub);
    object.writePointer(vtable);
  }
  if (vector.address === 0x46DBFC) {
    const vtable = Memory.alloc(0x40);
    const stub = Memory.alloc(Process.pageSize);
    stub.writeByteArray([0xC7, 0x41, 0x3C, 0x44, 0x33, 0x22, 0x11,
                         0xC3]);
    Memory.protect(stub, Process.pageSize, 'rwx');
    vtable.add(0x10).writePointer(stub);
    object.writePointer(vtable);
  }
  if (vector.address === 0x462987) {
    object.add(0x60).writeByteArray([
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]);
    const vtable = Memory.alloc(0x20);
    const stubs = Memory.alloc(Process.pageSize);
    stubs.writeByteArray([
      0xFF, 0x41, 0x60,
      0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x64,
      0xB8, 0x00, 0x00, 0x00, 0x00,
      0xC2, 0x04, 0x00,
      0xFF, 0x41, 0x68,
      0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x6C,
      0x8B, 0x44, 0x24, 0x08, 0x89, 0x41, 0x70,
      0x8B, 0x44, 0x24, 0x0C, 0x89, 0x41, 0x74,
      0xB8, 0x00, 0x00, 0x00, 0x00,
      0xC2, 0x0C, 0x00]);
    stubs.add(11).writeU32(vector.argument1);
    stubs.add(43).writeU32(vector.argument2);
    Memory.protect(stubs, Process.pageSize, 'rwx');
    vtable.add(0x08).writePointer(stubs);
    vtable.add(0x04).writePointer(stubs.add(18));
    object.writePointer(vtable);
  }
  if (vector.address === 0x46EA3D || vector.address === 0x46EB1A ||
      vector.address === 0x46EE94) {
    for (let index = 0x60; index < 0xA0; index++) object.add(index).writeU8(0);
    const outerVtable = Memory.alloc(0x20);
    const outerStub = Memory.alloc(Process.pageSize);
    outerStub.writeByteArray([
      0xFF, 0x41, 0x68,
      0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x6C,
      0x8B, 0x44, 0x24, 0x08, 0x89, 0x41, 0x70,
      0x8B, 0x44, 0x24, 0x0C, 0x89, 0x41, 0x74,
      0xB8, 0x00, 0x00, 0x00, 0x00,
      0xC2, 0x0C, 0x00]);
    outerStub.add(25).writeU32(vector.argument2);
    Memory.protect(outerStub, Process.pageSize, 'rwx');
    outerVtable.add(0x04).writePointer(outerStub);

    const nestedVtable = Memory.alloc(0x40);
    const nestedStub = Memory.alloc(Process.pageSize);
    nestedStub.writeByteArray([
      0x8B, 0x44, 0x24, 0x04,
      0xFF, 0x80, 0x80, 0x00, 0x00, 0x00,
      0x89, 0x80, 0x84, 0x00, 0x00, 0x00,
      0x8B, 0x4C, 0x24, 0x08,
      0x89, 0x88, 0x88, 0x00, 0x00, 0x00,
      0x8B, 0x4C, 0x24, 0x0C,
      0x89, 0x88, 0x8C, 0x00, 0x00, 0x00,
      0x8B, 0x4C, 0x24, 0x10,
      0x89, 0x88, 0x90, 0x00, 0x00, 0x00,
      0xB8, 0x00, 0x00, 0x00, 0x00,
      0xC2, 0x10, 0x00]);
    nestedStub.add(47).writeU32(vector.argument1);
    Memory.protect(nestedStub, Process.pageSize, 'rwx');
    nestedVtable.add(0x24).writePointer(nestedStub);

    object.writePointer(outerVtable);
    object.add(0x04).writePointer(object);
    const nestedOffset = vector.address === 0x46EE94 ? 0x0C : 0x24;
    object.add(nestedOffset).writePointer(nestedVtable);
  }
  if (vector.address === 0x46CFC3) {
    for (let index = 0x60; index < 0x78; index++) object.add(index).writeU8(0);
    const vtable = Memory.alloc(0x20);
    const stub = Memory.alloc(Process.pageSize);
    stub.writeByteArray([
      0xFF, 0x41, 0x68,
      0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x6C,
      0x8B, 0x44, 0x24, 0x08, 0x89, 0x41, 0x70,
      0x8B, 0x44, 0x24, 0x0C, 0x89, 0x41, 0x74,
      0xB8, 0x00, 0x00, 0x00, 0x00,
      0xC2, 0x0C, 0x00]);
    stub.add(25).writeU32(vector.argument5);
    Memory.protect(stub, Process.pageSize, 'rwx');
    vtable.add(0x1C).writePointer(stub);
    object.writePointer(vtable);
  }
  if (vector.address === 0x4031E8) {
    object.add(0).writeU8(4);
    for (let index = 0; index < 4; index++) {
      object.add(0x14 + index * 4).writePointer(object.add(0x240 + index * 0x20));
    }
    object.add(0x250).writeU8(
        vector.argument1 === 1 ? 3 : vector.argument1 === 2 ? 1 : 2);
    object.add(0x270).writeU8(3);
    object.add(0x290).writeU8(2);
    object.add(0x2B0).writeU8(1);
  }
  if (vector.address === 0x480580) {
    const counter = Memory.alloc(4);
    counter.writeU32(0);
    const callback = Memory.alloc(Process.pageSize);
    callback.writeByteArray([0xFF, 0x05]);
    callback.add(2).writeU32(counter.toUInt32());
    callback.add(6).writeU8(0xC3);
    Memory.protect(callback, Process.pageSize, 'rwx');
    moduleBase.add(0x4BCBF0 - 0x400000).writePointer(callback);
    vector.callbackCounter = counter;
  }
  if (vector.address === 0x403380) {
    const counter = Memory.alloc(4);
    counter.writeU32(0);
    const callback = Memory.alloc(Process.pageSize);
    callback.writeByteArray([0xFF, 0x05]);
    callback.add(2).writeU32(counter.toUInt32());
    callback.add(6).writeU8(0xC3);
    Memory.protect(callback, Process.pageSize, 'rwx');
    vector.callbackCounter403380 = counter;
    vector.callback403380 = callback;
  }
  if (vector.address === 0x462650) {
    if (vector.argument2 === 1) {
      object.writeU64(0);
      object.add(4).writeU32(0);
    } else {
      const second = Memory.alloc(12);
      second.add(0).writeU32(0);
      second.add(4).writeU32(0x2222);
      second.add(8).writeU32(0x5555AAAA);
      const first = Memory.alloc(12);
      first.add(0).writePointer(second);
      first.add(4).writeU32(0x1111);
      first.add(8).writeU32(0xAAAA5555);
      object.writePointer(first);
    }
  }
  if (vector.global_edit_address !== 0) {
    const globalAddress = moduleBase.add(
        vector.global_edit_address - 0x400000);
    if (vector.global_edit_address === 0x4AC63C ||
        vector.global_edit_address === 0x4BCC3C) {
      globalAddress.writeU8(vector.global_edit_value & 0xFF);
    } else if (vector.global_edit_address === 0x4B0770) {
      globalAddress.writeU16(vector.global_edit_value & 0xFFFF);
    } else {
      globalAddress.writeU32(vector.global_edit_value);
    }
  }
  if (vector.address === 0x482F20 || vector.address === 0x484DE0) {
    seedRegisteredLookup(vector.argument2, vector.argument1);
  }
  if (vector.address === 0x47D723) {
    const index = vector.argument2;
    const mode = vector.argument1;
    moduleBase.add(0x4BD044 - 0x400000).writeU32(index);
    moduleBase.add(0x4BA3E0 - 0x400000 + index * 4).writeU32(mode);
    moduleBase.add(0x4B9C70 - 0x400000 + index * 4)
        .writeU32(mode === 4 ? 0x11 : (mode === 5 ? 0x22 : 0x33));
    moduleBase.add(0x4B93B8 - 0x400000 + index * 4)
        .writeU32(mode === 4 ? 0x44 : (mode === 5 ? 0x55 : 0x66));
  }
  let objectPointerBuffer = null;
  if (vector.object_pointer_size !== 0) {
    const objectPointerPattern = [];
    for (let index = 0; index < vector.object_pointer_size; index++)
      objectPointerPattern.push((index * 11 + 5) & 0xFF);
    objectPointerBuffer = Memory.alloc(vector.object_pointer_size);
    objectPointerBuffer.writeByteArray(objectPointerPattern);
    if ([0x4150E7, 0x414EC4, 0x414F03, 0x415B0F, 0x415C67, 0x40FBA9,
         0x4174A2]
        .includes(vector.address) && vector.object_bytes) {
      if ((vector.object_bytes.length & 1) !== 0)
        throw new Error('invalid object byte string');
      for (let index = 0; index < vector.object_bytes.length; index += 2) {
        objectPointerBuffer.add(index / 2).writeU8(
            parseInt(vector.object_bytes.slice(index, index + 2), 16));
      }
    }
    if (vector.object_pointer_edit_enabled !== 0) {
      objectPointerBuffer.add(vector.object_pointer_edit_offset)
          .writeU32(vector.object_pointer_edit_value);
    }
    object.add(vector.object_pointer_offset).writePointer(objectPointerBuffer);
  }
  const argumentBuffers = [];
  const callArguments = [vector.argument0, vector.argument1, vector.argument2,
                         vector.argument3, vector.argument4, vector.argument5,
                         vector.argument6];
  if (vector.address === 0x4150E7) {
    callArguments[0] = object.toUInt32();
  }
  if (vector.address === 0x4174A2) {
    callArguments[0] = object.toUInt32();
  }
  if ([0x414EC4, 0x414F03, 0x415AD7, 0x415B0F, 0x415C67]
      .includes(vector.address)) {
    callArguments[0] = object.toUInt32();
  }
  if (vector.address === 0x45AA5C) {
    callArguments[0] = vector.argument0 & 0xFFFF;
    callArguments[3] = vector.argument0 >>> 31;
  }
  if (vector.address === 0x45ADE5) {
    callArguments[0] = vector.argument0 & 0xFF;
    callArguments[1] = (vector.argument0 >>> 8) & 0xFF;
    callArguments[2] = (vector.argument0 >>> 16) & 0xFF;
    callArguments[3] = vector.argument0 >>> 24;
    callArguments[4] = vector.argument1 & 0xFF;
    callArguments[5] = (vector.argument1 >>> 8) & 0xFF;
    callArguments[6] = (vector.argument1 >>> 16) & 0xFF;
  }
  if (vector.address === 0x47980D) {
    const unitBase = moduleBase.add(0x4B2C50 - 0x400000);
    unitBase.writeByteArray(new Uint8Array(0x102C));
    if (vector.argument1 !== 0) {
      const identities = [vector.argument2, 0x100, 0x50, 0x400, 0x200];
      const belowStatus = [0x10, 0x10, 0x10, 0x10, 0x10];
      const aboveStatus = [0x30, 0x23, 0x30, 0x30, 0x30];
      const mixedStatus = [0x10, 0x23, 0x10, 0x30, 0x22];
      const mixedConfiguration = [2, 2, 1, 2, 2];
      for (let index = 0; index < 5; index++) {
        const record = unitBase.add(index * 0x24);
        record.writeU32(identities[index]);
        record.add(0x04).writeU8(vector.argument1 === 1 ? belowStatus[index] :
            (vector.argument1 === 2 ? aboveStatus[index] : mixedStatus[index]));
        record.add(0x0C).writeU8(vector.argument1 === 3 ?
            mixedConfiguration[index] : 2);
      }
    }
  }
  if (vector.address === 0x403380) {
    callArguments[3] = vector.callback403380.toUInt32();
  }
  for (let argument = 0; argument < 7; argument++) {
    const size = vector.argument_buffer_sizes[argument];
    if (size === 0) {
      argumentBuffers.push(null);
      continue;
    }
    const bufferPattern = [];
    for (let index = 0; index < size; index++)
      bufferPattern.push((index * 11 + 5) & 0xFF);
    const buffer = Memory.alloc(size);
    buffer.writeByteArray(bufferPattern);
    argumentBuffers.push(buffer);
    callArguments[argument] = buffer.toUInt32();
    if (vector.argument_edit_enabled[argument] !== 0) {
      buffer.add(vector.argument_edit_offset[argument])
          .writeU32(vector.argument_edit_value[argument]);
    }
  }
  if (vector.address === 0x41004D || vector.address === 0x410077) {
    callArguments[0] = vector.argument0;
  }
  if (vector.argument1_zero_offset !== 0 &&
      vector.argument1_zero_offset <= vector.argument_buffer_sizes[1]) {
    argumentBuffers[1].add(vector.argument1_zero_offset - 1).writeU8(0);
  }
  if (vector.argument_buffer_edits &&
      vector.argument_buffer_edits !== '0') {
    for (const edit of vector.argument_buffer_edits.split('|')) {
      const parts = edit.split(':');
      const argument = parseInt(parts[0], 10);
      const offset = parseInt(parts[1], 10);
      const value = parseInt(parts[2], 16);
      if (!argumentBuffers[argument] ||
          offset > vector.argument_buffer_sizes[argument] ||
          offset + 4 > vector.argument_buffer_sizes[argument]) {
        throw new Error('invalid argument buffer edit');
      }
      argumentBuffers[argument].add(offset).writeU32(value);
    }
  }
  if (vector.address === 0x46CFC3) {
    if (argumentBuffers[2] === null || vector.argument_buffer_sizes[2] < 12) {
      throw new Error('missing compare context buffer');
    }
    argumentBuffers[2].writePointer(object);
    argumentBuffers[2].add(4).writeU32(vector.argument3);
    argumentBuffers[2].add(8).writeU32(vector.argument4);
  }
  if (vector.address === 0x41004D || vector.address === 0x410077) {
    objectPointerBuffer.add(vector.argument0 * 4)
        .writePointer(argumentBuffers[0]);
  }
  const hasIndirectArgument0 = vector.argument0_indirect_target !== 0;
  if (hasIndirectArgument0) {
    if (argumentBuffers[0] === null || argumentBuffers[1] === null ||
        vector.argument_buffer_sizes[0] < 4 ||
        vector.argument0_indirect_target > vector.argument_buffer_sizes[1]) {
      throw new Error('invalid indirect argument0 target');
    }
    argumentBuffers[0].writePointer(
        argumentBuffers[1].add(vector.argument0_indirect_target - 1));
  }
  if (vector.argument1_indirect_argument0_offset !== 0) {
    if (argumentBuffers[0] === null ||
        vector.argument1_indirect_argument0_offset >
            vector.argument_buffer_sizes[0]) {
      throw new Error('invalid argument1 argument0 offset');
    }
    callArguments[1] = argumentBuffers[0].add(
        vector.argument1_indirect_argument0_offset - 1).toUInt32();
  }
  if (vector.address === 0x481720) {
    const counter = Memory.alloc(4);
    counter.writeU32(0);
    const callback = Memory.alloc(Process.pageSize);
    callback.writeByteArray([0xFF, 0x05]);
    callback.add(2).writeU32(counter.toUInt32());
    callback.add(6).writeU8(0xC3);
    Memory.protect(callback, Process.pageSize, 'rwx');
    argumentBuffers[0].writePointer(callback);
    argumentBuffers[0].add(4).writePointer(callback);
    argumentBuffers[0].add(8).writePointer(callback);
    argumentBuffers[0].add(12).writePointer(callback);
    callArguments[0] = argumentBuffers[0].toUInt32();
    const rangeEnds = [16, 8, 0];
    callArguments[1] = argumentBuffers[0]
        .add(rangeEnds[vector.argument2] ?? 0).toUInt32();
    vector.startupCounter481720 = counter;
  }
  let startupState481600 = null;
  if (vector.address === 0x481600) {
    const counter = Memory.alloc(4);
    counter.writeU32(0);
    const callback = Memory.alloc(Process.pageSize);
    callback.writeByteArray([0xFF, 0x05]);
    callback.add(2).writeU32(counter.toUInt32());
    callback.add(6).writeU8(0xC3);
    Memory.protect(callback, Process.pageSize, 'rwx');
    const optionalAddress = moduleBase.add(0x4BD894 - 0x400000);
    const firstAddress = moduleBase.add(0x48B000 - 0x400000);
    const secondAddress = moduleBase.add(0x48B120 - 0x400000);
    startupState481600 = {
      counter,
      optionalAddress,
      optionalBackup: optionalAddress.readByteArray(4),
      firstAddress,
      firstBackup: firstAddress.readByteArray(0x120),
      secondAddress,
      secondBackup: secondAddress.readByteArray(12),
    };
    optionalAddress.writePointer(vector.argument0 === 0 ? callback : ptr(0));
    firstAddress.writeByteArray(new Uint8Array(0x120));
    secondAddress.writeByteArray(new Uint8Array(12));
    for (const offset of [0, 8, 24, 40])
      firstAddress.add(offset).writePointer(callback);
    for (const offset of [0, 8])
      secondAddress.add(offset).writePointer(callback);
  }
  let stringCompareGlobal481750 = null;
  if (vector.address === 0x481750) {
    const strings = [
      [0x41, 0x62, 0x43, 0, 0x61, 0x62, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0],
      [0x61, 0x62, 0x63, 0, 0x61, 0x62, 0x64, 0, 0, 0, 0, 0, 0, 0, 0, 0],
      [0x61, 0x62, 0x64, 0, 0x61, 0x62, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0],
      [0x5B, 0x5C, 0x7E, 0, 0x5B, 0x5C, 0x7E, 0, 0, 0, 0, 0, 0, 0, 0, 0],
      [0x41, 0x62, 0x43, 0, 0x61, 0x62, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    ];
    argumentBuffers[0].writeByteArray(strings[vector.argument2] ?? strings[0]);
    callArguments[0] = argumentBuffers[0].toUInt32();
    callArguments[1] = argumentBuffers[0].add(4).toUInt32();
    if (vector.argument2 >= 4) {
      const address = moduleBase.add(0x4BCCC0 - 0x400000);
      stringCompareGlobal481750 = {
        address,
        backup: address.readByteArray(4),
      };
    }
  }
  let heapRetryGlobal481000 = null;
  if (vector.address === 0x481000) {
    const global = moduleBase.add(0x4BCC48 - 0x400000);
    heapRetryGlobal481000 = {
      global,
      backup: global.readByteArray(4),
    };
    if (vector.argument2 === 3) {
      global.writeU32(0);
    } else {
      const callback = new NativeCallback(argument =>
          argument === vector.argument0 && vector.argument2 !== 2 ? 1 : 0,
          'int', ['uint'], 'mscdecl');
      keepAlive.push(callback);
      global.writePointer(callback);
    }
  }
  if (vector.address === 0x416DFA) {
    moduleBase.add(0x4AC63C - 0x400000)
        .writeU8(vector.argument0 & 0xFF);
  }
  if (vector.address === 0x477ADC) {
    const records = moduleBase.add(0x4B2C50 - 0x400000);
    for (let index = 0; index < 0x73 * 0x24; index++) {
      records.add(index).writeU8(0);
    }
    const setRecord = (index, identity, configured) => {
      const record = records.add(index * 0x24);
      record.writeU32(identity);
      record.add(0x0C).writeU8(configured);
    };
    if (vector.argument0 === 1) {
      setRecord(0, 0x735, 0);
      setRecord(1, 0x735, 1);
    } else if (vector.argument0 === 2) {
      setRecord(0, 0x735, 1);
      setRecord(1, 0x735, 1);
    } else if (vector.argument0 === 3) {
      setRecord(0x72, 0xABC, 1);
    } else if (vector.argument0 === 4) {
      setRecord(0, 0x10000735, 1);
    } else if (vector.argument0 === 5) {
      setRecord(0, 0x735, 1);
    }
  }
  if (vector.address === 0x456079) {
    const records = moduleBase.add(0x4B2C50 - 0x400000);
    for (let index = 0; index < 0x73 * 0x24; index++) {
      records.add(index).writeU8(0);
    }
    const setRecord = (index, identity, configured) => {
      const record = records.add(index * 0x24);
      record.writeU32(identity);
      record.add(0x0C).writeU8(configured);
    };
    if (vector.argument1 === 1) {
      setRecord(0, vector.argument0, 0);
    } else if (vector.argument1 === 2) {
      setRecord(0, vector.argument0, 1);
    } else if (vector.argument1 === 3) {
      setRecord(0, vector.argument0, 0);
      setRecord(1, vector.argument0 ^ 0x100000, 1);
      setRecord(2, vector.argument0, 1);
    } else if (vector.argument1 === 4) {
      setRecord(0x72, vector.argument0, 1);
    }
  }
  if (vector.address === 0x44FA7E || vector.address === 0x44FA1F) {
    const camera = moduleBase.add(0x4B4250 - 0x400000);
    camera.add(4).writeU32(
        vector.address === 0x44FA7E ? vector.argument1 : vector.argument2);
    camera.add(8).writeU32(
        vector.address === 0x44FA7E ? vector.argument2 : vector.argument3);
  }
  if (vector.address === 0x45602B || vector.address === 0x4560F0) {
    if (vector.address === 0x45602B)
      object.writeU32(0x735);
    const records = moduleBase.add(0x4B2C50 - 0x400000);
    for (let index = 0; index < 0x73 * 0x24; index++) {
      records.add(index).writeU8(0);
    }
    const setRecord = (index, identity, configuration, value) => {
      const record = records.add(index * 0x24);
      record.writeU32(identity);
      record.add(0x0C).writeU8(configuration);
      record.add(0x10).writeU32(value);
    };
    if (vector.argument0 === 2) {
      setRecord(0, 0x735, 1, 0x44);
    } else if (vector.argument0 === 3) {
      setRecord(0, 0x735, 2, 0x11223344);
    } else if (vector.argument0 === 4) {
      setRecord(0, 0x735, 2, 0);
    } else if (vector.argument0 === 5) {
      setRecord(0, 0x735, 0, 0xFFFFFFFF);
      setRecord(1, 0x1735, 2, 0x55);
      setRecord(2, 0x735, 2, 0x66);
    } else if (vector.argument0 === 6) {
      setRecord(0x72, 0x735, 2, 0x77);
    } else if (vector.argument0 === 7) {
      setRecord(0, 0x735, 2, 0x80000000);
    }
  }
  if (vector.address === 0x407907) {
    const conditions = moduleBase.add(0x4A1140 - 0x400000);
    const classes = moduleBase.add(0x4ABFA0 - 0x400000);
    for (let index = 0; index < 0x68 * 0x19; index++) {
      conditions.add(index).writeU8(0);
    }
    for (let index = 0; index < 0x35 * 0x1B; index++) {
      classes.add(index).writeU8(0);
    }
    const setCondition = (index, state, tag) => {
      conditions.add(index * 0x19 + 0x11).writeU8(state);
      conditions.add(index * 0x19 + 0x17).writeU8(tag);
    };
    const setClassByte = (entry, offset, value) => {
      classes.add(entry * 0x1B + offset).writeU8(value);
    };
    if (vector.argument1 === 1) {
      setCondition(1, 0x3F, 0);
    } else if (vector.argument1 === 2) {
      setCondition(2, 0x20, 5);
    } else if (vector.argument1 === 3) {
      setCondition(2, 0x20, 5);
    } else if (vector.argument1 === 4) {
      setCondition(2, 0x20, 0xFF);
    } else if (vector.argument1 === 5) {
      setCondition(2, 0x0D, 0);
      setClassByte(2, 0x16, 0xA5);
    } else if (vector.argument1 === 6) {
      setCondition(2, 0x0F, 0);
      setClassByte(3, 0x18, 0x5A);
    }
  }
  if ([0x43E480, 0x43E48F, 0x43E4BE].includes(vector.address)) {
    const unitRecords = new Uint8Array(0x102C);
    unitRecords.fill(vector.argument0 & 0xFF);
    moduleBase.add(0x4B2C50 - 0x400000).writeByteArray(unitRecords);
  }
  let gridLookupPatch = null;
  if (vector.address === 0x453840) {
    moduleBase.add(0x4B422C - 0x400000)
        .writeU8(vector.argument2 & 0xFF);
    moduleBase.add(0x4B422D - 0x400000)
        .writeU8((vector.argument2 >> 8) & 0xFF);
    const target = Memory.alloc(0x400);
    for (let index = 0; index < 0x400; index++) {
      target.add(index).writeU8(object.add(0x100 + index).readU8());
    }
    const container = moduleBase.add(0x4AF4A8 - 0x400000);
    const containerBackup = container.readByteArray(0x20);
    container.add(0x04).writeU32(0x400);
    container.add(0x0C).writePointer(target);
    container.add(0x10).writeU8(4);
    gridLookupPatch = {target, container, containerBackup};
  }
  if (vector.address === 0x43C548) {
    object.writeU32(0);
    actionValueInput43C548.add(0).writeU32(vector.argument6 % 401);
    actionValueInput43C548.add(4).writeU32(200);
    actionValueInput43C548.add(8).writeU32(vector.argument5);
    actionValueInput43C548.add(12).writeU32(vector.argument3);
    actionValueInput43C548.add(16).writeU32(vector.argument5 & 0xFF);
    actionValueInput43C548.add(20).writeU32(vector.argument3);
    actionValueInput43C548.add(24).writeU32(vector.argument4 % 6);
    if (!actionValuePatchesInstalled43C548) {
      for (const [address, replacement] of actionValueReplacements43C548) {
        installRelativeJump43C548(
            moduleBase.add(address - 0x400000), replacement);
      }
      actionValuePatchesInstalled43C548 = true;
    }
  }
  if (vector.address === 0x43C738) {
    actionAvailabilityEvents43C738 = '';
    actionAvailabilityInput43C738.marker = vector.argument1;
    actionAvailabilityInput43C738.selectorCalls = 0;
    actionAvailabilityInput43C738.selectorFirst =
        vector.argument2 & 0xFF;
    actionAvailabilityInput43C738.selectorSecond =
        vector.argument3 & 0xFF;
    if (!actionAvailabilityPatchesInstalled43C738) {
      for (const [address, replacement] of
           actionAvailabilityReplacements43C738) {
        installRelativeJump43C548(
            moduleBase.add(address - 0x400000), replacement);
      }
      actionAvailabilityPatchesInstalled43C738 = true;
    }
  }
  if (vector.address === 0x43C7D6) {
    actionAvailabilityEvents43C7D6 = '';
    actionAvailabilityInput43C7D6.special =
        vector.argument1 >>> 16;
    actionAvailabilityInput43C7D6.value =
        vector.argument2 & 0xFF;
    actionAvailabilityInput43C7D6.randomMask =
        (vector.argument2 >>> 8) & 0xFF;
    actionAvailabilityInput43C7D6.randomCalls = 0;
    if (!actionAvailabilityPatchesInstalled43C7D6) {
      for (const [address, replacement] of
           actionAvailabilityReplacements43C7D6) {
        installRelativeJump43C548(
            moduleBase.add(address - 0x400000), replacement);
      }
      actionAvailabilityPatchesInstalled43C7D6 = true;
    }
  }
  if (vector.address === 0x43C975) {
    actionAvailabilityEvents43C975 = '';
    actionAvailabilityInput43C975.low = vector.argument2 & 0xFF;
    actionAvailabilityInput43C975.high =
        (vector.argument2 >>> 8) & 0xFF;
    actionAvailabilityInput43C975.randomMask =
        (vector.argument2 >>> 16) & 0xFF;
    actionAvailabilityInput43C975.randomCalls = 0;
    if (!actionAvailabilityPatchesInstalled43C975) {
      for (const [address, replacement] of
           actionAvailabilityReplacements43C975) {
        installRelativeJump43C548(
            moduleBase.add(address - 0x400000), replacement);
      }
      actionAvailabilityPatchesInstalled43C975 = true;
    }
  }
  if (vector.address === 0x45AA5C) {
    actionCommandEvents45AA5C = '';
    restoreRelativeJump43C548(
        moduleBase.add(0x45AA5C - 0x400000));
    if (!actionCommandPatchesInstalled45AA5C) {
      for (const [address, replacement] of actionCommandReplacements45AA5C) {
        installRelativeJump43C548(
            moduleBase.add(address - 0x400000), replacement);
      }
      actionCommandPatchesInstalled45AA5C = true;
    }
  }
  if (vector.address === 0x45ADE5) {
    actionAreaEvents45ADE5 = '';
    actionAreaScenario45ADE5 = vector.argument2 & 0xFF;
    if (!actionAreaPatchesInstalled45ADE5) {
      restoreRelativeJump43C548(
          moduleBase.add(0x45AA5C - 0x400000));
      for (const [address, replacement] of actionAreaReplacements45ADE5) {
        installRelativeJump43C548(
            moduleBase.add(address - 0x400000), replacement);
      }
      actionAreaPatchesInstalled45ADE5 = true;
    }
  }
  let actionDispatchPatched4150E7 = false;
  if (vector.address === 0x4150E7) {
    actionDispatchEvents4150E7 = '';
    actionDispatchInput4150E7.validation = vector.argument0 >>> 0;
    actionDispatchInput4150E7.configuration = vector.argument1 & 0xFF;
    actionDispatchInput4150E7.identity = vector.argument2 >>> 0;
    for (const [address, replacement] of actionDispatchReplacements4150E7) {
      const target = moduleBase.add(address - 0x400000);
      restoreRelativeJump43C548(target);
      installRelativeJump43C548(target, replacement);
    }
    actionDispatchPatched4150E7 = true;
  }
  let actionHandlerDelayPatched41 = false;
  let actionHandlerResetPatched41 = false;
  if ([0x414EC4, 0x414F03, 0x455FFD, 0x415795, 0x415890,
       0x415AD7, 0x415B0F, 0x415C67].includes(vector.address)) {
    actionHandlerEvents41 = '';
  }
  if (vector.address === 0x415B0F) {
    installRelativeJump43C548(
        moduleBase.add(0x42C522 - 0x400000),
        actionHandlerDelayReplacement41);
    actionHandlerDelayPatched41 = true;
  }
  if (vector.address === 0x415C67) {
    installRelativeJump43C548(
        moduleBase.add(0x426BD5 - 0x400000),
        actionHandlerResetReplacement41);
    actionHandlerResetPatched41 = true;
  }
  let exitRegistrationCounter = null;
  let exitRegistrationHook = null;
  if (vector.address === 0x4072BD) {
    actionScore4072BD = vector.argument0 & 0xFF;
    actionScoreWrapperAddress4072BD.writeByteArray(
        actionScoreWrapperOriginal4072BD);
    Memory.protect(actionScoreWrapperAddress4072BD, 0x3F, 'rwx');
    actionScoreWrapperAddress4072BD.add(0x0F).writeS32(
        actionScoreReplacement4072BD.sub(
            actionScoreWrapperAddress4072BD.add(0x13)).toInt32());
    actionScoreWrapperAddress4072BD.add(0x2C).writeS32(
        actionScoreReplacement4072BD.sub(
            actionScoreWrapperAddress4072BD.add(0x30)).toInt32());
    Interceptor.flush();
  }
  if (vector.address === 0x43E480) {
    exitRegistrationCounter = Memory.alloc(4);
    exitRegistrationCounter.writeU32(0);
    exitRegistrationHook = new NativeCallback(argument => {
      exitRegistrationCounter.writeU32(argument >>> 0);
      return 1;
    }, 'int', ['uint'], 'mscdecl');
    keepAlive.push(exitRegistrationHook);
    Interceptor.replace(moduleBase.add(0x481080 - 0x400000),
                        exitRegistrationHook);
  }
  const returned = invokeFunction
      ? spec[4](object, callArguments[0], callArguments[1],
                callArguments[2], callArguments[3],
                callArguments[4], callArguments[5], callArguments[6])
      : 0;
  if (actionDispatchPatched4150E7) {
    for (const [address] of actionDispatchReplacements4150E7) {
      restoreRelativeJump43C548(moduleBase.add(address - 0x400000));
    }
  }
  if (actionHandlerDelayPatched41) {
    restoreRelativeJump43C548(moduleBase.add(0x42C522 - 0x400000));
  }
  if (actionHandlerResetPatched41) {
    restoreRelativeJump43C548(moduleBase.add(0x426BD5 - 0x400000));
  }
  if (gridLookupPatch !== null) {
    for (let index = 0; index < 0x400; index++) {
      object.add(0x100 + index)
          .writeU8(gridLookupPatch.target.add(index).readU8());
    }
    gridLookupPatch.container
        .writeByteArray(gridLookupPatch.containerBackup);
  }
  if (exitRegistrationHook !== null) {
    Interceptor.revert(moduleBase.add(0x481080 - 0x400000));
  }
  if (vector.address === 0x462650) {
    object.writeU64(0);
    object.add(4).writeU32(0);
  }
  if (vector.address === 0x472B60 || vector.address === 0x40E2C0 ||
      vector.address === 0x46DBFC || vector.address === 0x462987 ||
      vector.address === 0x46CFC3) {
    object.writeU32(0);
  }
  if (vector.address === 0x46CFC3) argumentBuffers[2].writeU32(0);
  if (vector.address === 0x4031E8) {
    for (let index = 0; index < 4; index++) {
      object.add(0x14 + index * 4).writePointer(ptr(0));
    }
  }
  if (vector.address === 0x46EA3D || vector.address === 0x46EB1A ||
      vector.address === 0x46EE94) {
    object.writeU32(0);
    object.add(0x04).writeU32(0);
    object.add(0x84).writeU32(0);
    const nestedOffset = vector.address === 0x46EE94 ? 0x0C : 0x24;
    object.add(nestedOffset).writeU32(0);
  }
  if (vector.address === 0x481720) {
    for (let index = 0; index < 16; index++) {
      argumentBuffers[0].add(index).writeU8(0);
    }
  }
  if (startupState481600 !== null) {
    startupState481600.optionalAddress.writeByteArray(
        startupState481600.optionalBackup);
    startupState481600.firstAddress.writeByteArray(
        startupState481600.firstBackup);
    startupState481600.secondAddress.writeByteArray(
        startupState481600.secondBackup);
  }
  if (stringCompareGlobal481750 !== null) {
    stringCompareGlobal481750.address.writeByteArray(
        stringCompareGlobal481750.backup);
  }
  if (heapRetryGlobal481000 !== null) {
    heapRetryGlobal481000.global.writeByteArray(
        heapRetryGlobal481000.backup);
  }
  if (vector.address === 0x41004D || vector.address === 0x410077) {
    for (let index = 0; index < vector.object_pointer_size; index++) {
      objectPointerBuffer.add(index).writeU8(0);
    }
  }
  let indirectArgument0OffsetAfterCall = 0xFFFFFFFF;
  if (hasIndirectArgument0) {
    const pointerAfter = argumentBuffers[0].readU32();
    const bufferBegin = argumentBuffers[1].toUInt32();
    if (pointerAfter >= bufferBegin &&
        pointerAfter - bufferBegin < vector.argument_buffer_sizes[1]) {
      indirectArgument0OffsetAfterCall = (pointerAfter - bufferBegin) >>> 0;
    }
    for (let index = 0; index < 4; index++) {
      argumentBuffers[0].add(index).writeU8((index * 11 + 5) & 0xFF);
    }
  }
  let pointerPreserved = '';
  let pointerOffsetAfterCall = 0xFFFFFFFF;
  let secondaryPointerOffsetAfterCall = 0xFFFFFFFF;
  if (objectPointerBuffer !== null) {
    const pointerBefore = objectPointerBuffer.toUInt32();
    const pointerAfter = object.add(vector.object_pointer_offset).readU32();
    const preserved = pointerAfter === pointerBefore;
    pointerPreserved = preserved ? '01' : '00';
    if (pointerAfter >= pointerBefore &&
        pointerAfter - pointerBefore < vector.object_pointer_size) {
      pointerOffsetAfterCall = (pointerAfter - pointerBefore) >>> 0;
    }
    for (let index = 0; index < 8; index++) {
      object.add(vector.object_pointer_offset + index).writeU8(
          ((vector.object_pointer_offset + index) * 7 + 3) & 0xFF);
    }
    if (vector.address === 0x40FB78 || vector.address === 0x40FBA9) {
      const secondaryPointerAfter = object.add(0x0C).readU32();
      if (secondaryPointerAfter >= pointerBefore &&
          secondaryPointerAfter - pointerBefore < vector.object_pointer_size) {
        secondaryPointerOffsetAfterCall =
            (secondaryPointerAfter - pointerBefore) >>> 0;
      }
      for (let index = 0; index < 8; index++) {
        object.add(0x0C + index).writeU8(((0x0C + index) * 7 + 3) & 0xFF);
      }
    }
  }
  let value = 0;
  if (spec[3] === 2) value = returned & 0xFF;
  if (spec[3] === 3) value = returned >>> 0;
  if (spec[3] === 4) value = returned & 0xFFFF;
  if (spec[3] === 5) value = ptr(returned >>> 0).sub(object).toInt32() >>> 0;
  if (spec[3] === 6) {
    value = ptr(returned >>> 0).sub(argumentBuffers[0]).toInt32() >>> 0;
  }
  if (spec[3] === 7) {
    if (vector.address === 0x456079 && (returned >>> 0) === 0xFFFFFFFF) {
      value = 0xFFFFFFFF;
    } else {
      value = (returned >>> 0) === 0 ? 0 :
          ptr(returned >>> 0).sub(moduleBase).toInt32() >>> 0;
    }
  }
  if (spec[3] === 8) {
    value = ptr(returned >>> 0).sub(objectPointerBuffer).toInt32() >>> 0;
  }
  if (spec[3] === 9) {
    value = ptr(returned >>> 0).sub(argumentBuffers[1]).toInt32() >>> 0;
  }
  if (spec[3] === 10) {
    value = vector.argument0 === 5 ?
        ptr(returned >>> 0).sub(objectPointerBuffer).toInt32() >>> 0 :
        returned >>> 0;
  }
  if (spec[3] === 11) {
    value = returned.toString(16).padStart(16, '0');
  }
  let memory = '';
  for (let index = 0; index < __OBJECT_SIZE__; index++) {
    memory += object.add(index).readU8().toString(16).padStart(2, '0');
  }
  for (const address of [0x4BC014, 0x4BCB88, 0x48ECD4, 0x4BCC48]) {
    memory += hex8(moduleBase.add(address - 0x400000).readU32());
  }
  for (const address of [0x4ABF98, 0x4ABF9C, 0x4AF4BC]) {
    memory += hex8(moduleBase.add(address - 0x400000).readU32());
  }
  memory += moduleBase.add(0x498074 - 0x400000).readU16()
      .toString(16).padStart(4, '0');
  memory += hex8(moduleBase.add(0x4AE4C0 - 0x400000).readU32());
  memory += moduleBase.add(0x497AE0 - 0x400000).readU16()
      .toString(16).padStart(4, '0');
  for (const address of [0x492E20, 0x492E08, 0x4AE4BC, 0x4B69B0, 0x4B69B4]) {
    memory += hex8(moduleBase.add(address - 0x400000).readU32());
  }
  memory += moduleBase.add(0x4B0770 - 0x400000).readU16()
      .toString(16).padStart(4, '0');
  memory += moduleBase.add(0x4B0772 - 0x400000).readU16()
      .toString(16).padStart(4, '0');
  for (const address of [0x4AE4B8, 0x4AAB90, 0x4AEB48, 0x4AAB78,
                         0x4AF4B8, 0x4AE4D8, 0x4AF4A0, 0x4AEB60,
                         0x4AF488, 0x4A1120]) {
    memory += moduleBase.add(address - 0x400000).readU8()
        .toString(16).padStart(2, '0');
  }
  memory += hex8(moduleBase.add(0x498070 - 0x400000).readU32());
  memory += moduleBase.add(0x4B422C - 0x400000).readU8()
      .toString(16).padStart(2, '0');
  memory += moduleBase.add(0x4B422D - 0x400000).readU8()
      .toString(16).padStart(2, '0');
  memory += moduleBase.add(0x4AC63C - 0x400000).readU8()
      .toString(16).padStart(2, '0');
  memory += moduleBase.add(0x4BCC3C - 0x400000).readU8()
      .toString(16).padStart(2, '0');
  memory += hex8(moduleBase.add(0x4BCCD0 - 0x400000).readU32());
  memory += hex8(moduleBase.add(0x4BD004 - 0x400000).readU32());
  for (let index = 0; index < 0x79; index++) {
    memory += moduleBase.add(0x4B6930 - 0x400000 + index).readU8()
        .toString(16).padStart(2, '0');
  }
  for (let index = 0; index < 0x4A; index++) {
    memory += moduleBase.add(0x492F38 - 0x400000 + index).readU8()
        .toString(16).padStart(2, '0');
  }
  if (vector.address === 0x416DFA) {
    memory += hex8(moduleBase.add(0x4B3D10 - 0x400000).readU32());
  }
  if (vector.address === 0x427B5C) {
    for (let index = 0; index < 10000; index++) {
      memory += moduleBase.add(0x498080 - 0x400000 + index * 2).readU16()
          .toString(16).padStart(4, '0');
    }
  }
  if ([0x42B401, 0x42B440, 0x42B422, 0x42B461, 0x47435F, 0x45F89E, 0x41957F, 0x41EF4F,
       0x41F838, 0x41EF8E, 0x425B7F, 0x449CD2].includes(vector.address)) {
    for (const [base, size] of [[0x4AC538, 4], [0x4AC640, 4],
                                [0x4B69B8, 0x24], [0x4B6028, 0x0C],
                                [0x496F38, 0x11], [0x497A78, 0x18],
                                [0x497AA0, 0x40], [0x497FB0, 0x40],
                                [0x4B3D08, 0x12]]) {
      for (let index = 0; index < size; index++) {
        memory += moduleBase.add(base - 0x400000 + index).readU8()
            .toString(16).padStart(2, '0');
      }
    }
  }
  if ([0x43E480, 0x43E48F, 0x43E4BE].includes(vector.address)) {
    for (let index = 0; index < 0x102C; index++) {
      memory += moduleBase.add(0x4B2C50 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
  }
  if (exitRegistrationCounter !== null) {
    memory += hex8(exitRegistrationCounter.readU32());
  }
  if (vector.address === 0x480580) {
    memory += hex8(vector.callbackCounter.readU32());
    moduleBase.add(0x4BCBF0 - 0x400000).writeU32(0);
  }
  if (vector.address === 0x403380) {
    memory += hex8(vector.callbackCounter403380.readU32());
  }
  if (vector.address === 0x481720) {
    memory += hex8(vector.startupCounter481720.readU32());
  }
  if (vector.address === 0x481600) {
    memory += hex8(startupState481600.counter.readU32());
  }
  for (const address of [0x4BC01C, 0x4BC020, 0x4BC024]) {
    memory += hex8(moduleBase.add(address - 0x400000).readU32());
  }
  for (let address = 0x4BA3C0; address < 0x4BA3E0; address += 2) {
    memory += moduleBase.add(address - 0x400000).readU16()
        .toString(16).padStart(4, '0');
  }
  if (hasIndirectArgument0) {
    memory += hex8(indirectArgument0OffsetAfterCall);
  }
  if (objectPointerBuffer !== null) {
    memory += pointerPreserved;
    memory += hex8(pointerOffsetAfterCall);
    if (vector.address === 0x40FB78 || vector.address === 0x40FBA9)
      memory += hex8(secondaryPointerOffsetAfterCall);
  }
  if (objectPointerBuffer !== null) {
    for (let index = 0; index < vector.object_pointer_size; index++)
      memory += objectPointerBuffer.add(index).readU8().toString(16).padStart(2, '0');
  }
  for (let argument = 0; argument < 7; argument++) {
    const buffer = argumentBuffers[argument];
    if (buffer === null) continue;
    for (let index = 0; index < vector.argument_buffer_sizes[argument]; index++)
      memory += buffer.add(index).readU8().toString(16).padStart(2, '0');
  }
  const surfaceIndex = moduleBase.add(0x4BD044 - 0x400000).readU32();
  memory += hex8(surfaceIndex);
  memory += hex8(moduleBase.add(0x4B9220 - 0x400000)
      .add(surfaceIndex * 4).readU32());
  memory += hex8(moduleBase.add(0x4B9AE0 - 0x400000)
      .add(surfaceIndex * 4).readU32());
  memory += hex8(moduleBase.add(0x4B88B8 - 0x400000)
      .add(surfaceIndex * 4).readU32());
  memory += hex8(moduleBase.add(0x4B8278 - 0x400000)
      .add(surfaceIndex * 4).readU32());
  memory += hex8(moduleBase.add(0x4BA3E0 - 0x400000)
      .add(surfaceIndex * 4).readU32());
  memory += hex8(moduleBase.add(0x4B75C0 - 0x400000)
      .add(surfaceIndex * 4).readU32());
  for (const address of [0x4B9C70, 0x4B93B8, 0x4B80E8, 0x4B8408]) {
    memory += hex8(moduleBase.add(address - 0x400000)
        .add(surfaceIndex * 4).readU32());
  }
  const clipBase = moduleBase.add(0x4BD120 - 0x400000)
      .add(surfaceIndex * 16);
  for (const offset of [0, 4, 8, 12]) {
    memory += hex8(clipBase.add(offset).readU32());
  }
  memory += hex8(moduleBase.add(0x4B8A48 - 0x400000)
      .add(surfaceIndex * 4).readU32());
  memory += hex8(moduleBase.add(0x4BA21C - 0x400000).readU32());
  if (vector.address === 0x47D38D) {
    for (let index = 0; index < 0xC0; index++) {
      memory += moduleBase.add(0x4BD060 - 0x400000).add(index).readU8()
          .toString(16).padStart(2, '0');
    }
    memory += hex8(moduleBase.add(0x4BD760 - 0x400000).readU32());
  }
  if (vector.address === 0x483790 || vector.address === 0x4837D0 ||
      vector.address === 0x4834D0 || vector.address === 0x4839B0) {
    for (let index = 0; index < 0x101; index++) {
      memory += moduleBase.add(0x4BCDE8 - 0x400000).add(index).readU8()
          .toString(16).padStart(2, '0');
    }
    for (let index = 0; index < 0x100; index++) {
      memory += moduleBase.add(0x4BCEF0 - 0x400000).add(index).readU8()
          .toString(16).padStart(2, '0');
    }
    for (const address of [0x4BCFF0, 0x4BD884, 0x4BCFF4, 0x4BCFF8,
                           0x4BCFFC, 0x4BD000, 0x4BD018, 0x4BD020]) {
      memory += hex8(moduleBase.add(address - 0x400000).readU32());
    }
  }
  if (vector.address === 0x47D723) {
    for (let index = 0; index < 0x10; index++) {
      memory += moduleBase.add(0x4B78E8 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
  }
  if (vector.address === 0x426EFE) {
    for (let index = 0; index < 15; index++) {
      memory += moduleBase.add(0x49EFB0 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
  }
  if (vector.address === 0x479694 || vector.address === 0x47980D) {
    for (let index = 0; index < 0x200; index++) {
      memory += hex8(moduleBase.add(0x4B6CF0 - 0x400000 + index * 4)
          .readU32());
    }
  }
  if (vector.address === 0x482F90) {
    for (let index = 0; index < 0x101; index++) {
      memory += moduleBase.add(0x4BCDE8 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
    for (let index = 0; index < 0x100; index++) {
      memory += moduleBase.add(0x49159A - 0x400000 + index * 2).readU16()
          .toString(16).padStart(4, '0');
    }
  }
  if (vector.address === 0x482F20 || vector.address === 0x484DE0) {
    memory += moduleBase.add(0x48F3C8 - 0x400000).readU32()
        .toString(16).padStart(8, '0');
    for (let index = 0; index < 10; index++) {
      const base = 0x48F348 - 0x400000 + index * 12;
      for (let field = 0; field < 3; field++) {
        memory += moduleBase.add(base + field * 4).readU32()
            .toString(16).padStart(8, '0');
      }
    }
  }
  if (vector.address === 0x426F52 || vector.address === 0x426BD5 ||
      vector.address === 0x426C32 || vector.address === 0x413652 ||
      vector.address === 0x427040 || vector.address === 0x426FF1 ||
      vector.address === 0x427E77 || vector.address === 0x427C37) {
    for (let index = 0; index < 15; index++) {
      memory += moduleBase.add(0x49EFB0 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
    for (let index = 0; index < 15; index++) {
      memory += moduleBase.add(0x498060 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
    for (let index = 0; index < 0x2000; index++) {
      memory += moduleBase.add(0x49CF68 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
    memory += moduleBase.add(0x49CEE4 - 0x400000).readU16()
        .toString(16).padStart(4, '0');
    if (vector.address === 0x427E77 || vector.address === 0x427C37) {
      const count = moduleBase.add(0x498074 - 0x400000).readU16();
      for (let index = 0; index < count; index++) {
        const selected = ptr(moduleBase.add(
            0x49EFC0 - 0x400000 + index * 4).readU32());
        memory += hex8(selected.sub(
            moduleBase.add(0x49CF68 - 0x400000)).toInt32() >>> 0);
      }
    }
  }
  if (vector.address === 0x462765 || vector.address === 0x40E290 ||
      vector.address === 0x472820 || vector.address === 0x463BAD ||
      vector.address === 0x40E250 || vector.address === 0x40E210 ||
      vector.address === 0x40E410 || vector.address === 0x40E3E0 ||
      vector.address === 0x40DF70 ||
      vector.address === 0x43E410 || vector.address === 0x472940 ||
      vector.address === 0x472B40 || vector.address === 0x472ED0 ||
      vector.address === 0x473030 || vector.address === 0x473060 ||
      vector.address === 0x475600 || vector.address === 0x475810 ||
      vector.address === 0x475750 || vector.address === 0x475770 ||
      vector.address === 0x40E0B0 || vector.address === 0x463322 ||
      vector.address === 0x41C3F0 || vector.address === 0x472D40 ||
      vector.address === 0x472D80 || vector.address === 0x472E90 ||
      vector.address === 0x47B3C0) {
    memory += hex8(moduleBase.add(0x4B68C8 - 0x400000).readU32());
  }
  if (vector.address === 0x4785E5) {
    for (let index = 0; index < 0x60; index++) {
      memory += moduleBase.add(0x4B6C78 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
    memory += hex8(moduleBase.add(0x4B68C8 - 0x400000).readU32());
  }
  if (vector.address === 0x43C738) memory += actionAvailabilityEvents43C738;
  if (vector.address === 0x43C7D6) memory += actionAvailabilityEvents43C7D6;
  if (vector.address === 0x43C975) memory += actionAvailabilityEvents43C975;
  if (vector.address === 0x45AA5C) memory += actionCommandEvents45AA5C;
  if (vector.address === 0x45ADE5) memory += actionAreaEvents45ADE5;
  if (vector.address === 0x4150E7) memory += actionDispatchEvents4150E7;
  if ([0x414EC4, 0x414F03, 0x455FFD, 0x415795, 0x415890,
       0x415AD7, 0x415B0F, 0x415C67].includes(vector.address)) {
    for (let index = 0; index < 0x12; index++) {
      memory += moduleBase.add(0x4B3D08 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
    for (let index = 0; index < 0x30; index++) {
      memory += moduleBase.add(0x4B0770 - 0x400000 + index).readU8()
          .toString(16).padStart(2, '0');
    }
    memory += actionHandlerEvents41;
  }
  const renderedValue = spec[3] === 11 ? value : hex8(value);
  return hex8(vector.address) + '\t' + spec[3] + '\t' +
      hex8(vector.argument0) + '\t' + hex8(vector.argument1) + '\t' +
      hex8(vector.argument2) + '\t' + renderedValue + '\t' + memory;
}

for (const address of [0x4BC014, 0x4BCB88, 0x48ECD4, 0x4BCC48]) {
  moduleBase.add(address - 0x400000).writeU32(0);
}
moduleBase.add(0x4BCCD0 - 0x400000).writeU32(0);
moduleBase.add(0x4BD004 - 0x400000).writeU32(0);
moduleBase.add(0x4ABF98 - 0x400000).writeU32(0x4ABF98);
moduleBase.add(0x4ABF9C - 0x400000).writeU32(0);
moduleBase.add(0x4AF4BC - 0x400000).writeU32(0x4AF4BC);
moduleBase.add(0x498074 - 0x400000).writeU16(0x8074);
moduleBase.add(0x4AE4C0 - 0x400000).writeU32(1);
moduleBase.add(0x497AE0 - 0x400000).writeU16(0);
moduleBase.add(0x492E20 - 0x400000).writeU32(0x492E20);
moduleBase.add(0x492E08 - 0x400000).writeU32(0x492E08);
moduleBase.add(0x4AE4BC - 0x400000).writeU32(0x4AE4BC);
moduleBase.add(0x4B69B0 - 0x400000).writeU32(0x4B69B0);
moduleBase.add(0x4B69B4 - 0x400000).writeU32(0x69B4);
moduleBase.add(0x4B0770 - 0x400000).writeU16(0);
moduleBase.add(0x4B0772 - 0x400000).writeU16(0x0772);
for (const address of [0x4AE4B8, 0x4AAB90, 0x4AEB48, 0x4AAB78,
                       0x4AF4B8, 0x4AE4D8, 0x4AF4A0, 0x4AEB60,
                       0x4AF488, 0x4A1120]) {
  moduleBase.add(address - 0x400000).writeU8(0x5a);
}
moduleBase.add(0x498070 - 0x400000).writeU32(0);
moduleBase.add(0x4B422C - 0x400000).writeU8(0);
moduleBase.add(0x4B422D - 0x400000).writeU8(0);
moduleBase.add(0x4BCC3C - 0x400000).writeU8(0);
for (let address = 0x4BA3C0; address < 0x4BA3E0; address += 2) {
  moduleBase.add(address - 0x400000).writeU16(0);
}
for (const address of [0x4BC01C, 0x4BC020, 0x4BC024]) {
  moduleBase.add(address - 0x400000).writeU32(0);
}
function emitRows(rows) {
  for (let index = 0; index < rows.length; index += 64) {
    send({rows: rows.slice(index, index + 64)});
  }
  send({done: true});
}

setImmediate(() => {
  const firstActionValueIndex = vectors.findIndex(
      vector => vector.address === 0x43C548);
  if (firstActionValueIndex >= 0 &&
      vectors.slice(firstActionValueIndex).some(
          vector => vector.address !== 0x43C548 &&
                    vector.address !== 0x43C738 &&
                    vector.address !== 0x43C7D6 &&
                    vector.address !== 0x43C975 &&
                    vector.address !== 0x45AA5C &&
                    vector.address !== 0x45ADE5)) {
    send({error: 'action-value vectors must be terminal'});
    return;
  }
  const deferred = vectors.some(vector =>
      vector.address === 0x4834D0 || vector.address === 0x4837D0 ||
      vector.address === 0x4839B0);
  if (!deferred) {
    const output = [];
    try {
      for (const vector of vectors) output.push(snapshot(vector));
    } catch (error) {
      send({error: String(error && error.stack || error)});
      return;
    }
    emitRows(output);
    return;
  }

  Interceptor.attach(moduleBase.add(0x4839B0 - 0x400000), {
    onEnter() {
      const output = [];
      try {
        for (const vector of vectors) {
          if (vector.address === 0x4839B0) {
            const initializeCodePage = new NativeFunction(
                moduleBase.add(0x4834D0 - 0x400000), 'int', ['int'],
                'mscdecl');
            initializeCodePage(-3);
            output.push(snapshot(vector, false));
          } else {
            output.push(snapshot(vector));
          }
        }
      } catch (error) {
        send({error: String(error && error.stack || error)});
        return;
      }
      emitRows(output);
      this.context.eip = this.returnAddress;
      this.context.esp = this.context.esp.add(4);
    }
  });
});
'''


def run_native(vectors, executable, working_directory):
    try:
        import frida
    except ImportError as error:
        raise RuntimeError('Frida is required for native differential tests') from error

    finished = threading.Event()
    native_rows = []
    worker_errors = []

    def on_message(message, data):
        if message.get('type') == 'error':
            worker_errors.append(message.get('description', 'native worker failed'))
            finished.set()
            return
        if message.get('type') != 'send':
            return
        payload = message.get('payload', {})
        if 'error' in payload:
            worker_errors.append(payload['error'])
            finished.set()
        elif 'rows' in payload:
            native_rows.extend(payload['rows'])
        elif payload.get('done'):
            finished.set()

    specs = {str(address): list(spec) for address, spec in CALL_SPECS.items()}
    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__SPECS__', json.dumps(specs, separators=(',', ':')))
              .replace('__OBJECT_SIZE__', str(OBJECT_SIZE)))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(working_directory), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        if any(vector['address'] in {0x004834D0, 0x004837D0, 0x004839B0}
               for vector in vectors):
            device.resume(pid)
        if not finished.wait(300):
            raise RuntimeError('native differential worker produced no snapshot')
        if worker_errors:
            raise RuntimeError(worker_errors[0])
        return native_rows
    finally:
        if session is not None:
            session.detach()
        device.kill(pid)


def run_cxx(probe, vectors_path, case=None, address=None):
    command = [str(probe), str(vectors_path)]
    if case:
        command.append(case)
    if address is not None:
        if not case:
            command.append('')
        command.extend(['--address', hex(address)])
    completed = subprocess.run(
        command, check=True, capture_output=True,
        text=True, encoding='utf-8')
    return completed.stdout.splitlines()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--suite', default='trivial-calls')
    parser.add_argument('--case')
    parser.add_argument('--address', type=lambda value: int(value, 0))
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    working_directory = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors)
    if args.address is not None:
        vectors = [vector for vector in vectors
                   if vector['address'] == args.address]
        if not vectors:
            raise ValueError('differential address was not found: '
                             + hex(args.address))
    if args.case:
        vectors = [vector for vector in vectors if vector['case'] == args.case]
        if not vectors:
            raise ValueError('differential case was not found: ' + args.case)
    reference = load_reference_image()
    actual_digest = sha256(executable)
    if actual_digest != reference['sha256']:
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    cxx_rows = run_cxx(
        probe, args.vectors.resolve(), args.case, args.address)
    if args.address is not None:
        cxx_rows = [row for row in cxx_rows
                    if int(row.split('\t', 1)[0], 16) == args.address]
    native_rows = run_native(vectors, executable, working_directory)
    if cxx_rows != native_rows:
        for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
            if expected != actual:
                print('mismatch at vector ' + str(index))
                mismatch = next((
                    position for position, pair in enumerate(zip(expected, actual))
                    if pair[0] != pair[1]), min(len(expected), len(actual)))
                field = expected[:mismatch].count('\t')
                start = max(0, mismatch - 24)
                end = min(max(len(expected), len(actual)), mismatch + 25)
                print('row lengths: C++=' + str(len(expected)) +
                      ' native=' + str(len(actual)))
                print('byte offset ' + str(mismatch) + ', field ' + str(field))
                print('C++:    ' + expected[start:end])
                print('native: ' + actual[start:end])
                break
        if len(cxx_rows) != len(native_rows):
            print('row count mismatch: C++=' + str(len(cxx_rows)) +
                  ' native=' + str(len(native_rows)))
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    report = {
        'schemaVersion': 1,
        'suite': args.suite,
        'nativeImage': 'Ekd5.exe',
        'nativeImageSha256': actual_digest,
        'cxxProbeSha256': sha256(probe),
        'vectorCount': len(vectors),
        'outputSha256': output_digest,
        'functions': sorted({f"0x{vector['address']:08X}"
                             for vector in vectors}),
    }
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps(report, indent=2) + '\n',
                               encoding='utf-8')
    print('PASS: ' + str(len(vectors)) + ' native/C++ snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
