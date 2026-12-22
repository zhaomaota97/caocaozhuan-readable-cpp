#!/usr/bin/env python3
'''Generate a compile-oriented C/C++ draft from fixed decompiler evidence.

The output is deliberately called a draft. This tool only performs mechanical
transformations required to feed Ghidra's C-like output to a compiler. Every
non-mechanical difference is recorded as an unresolved semantic gap instead of
being reported as verified translation.
'''
import argparse
import csv
import re
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'pseudocode'
PRELUDE = ROOT / 'src' / 'recovered' / 'native_prelude.hpp'
OVERRIDES = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'signature-overrides.tsv'
INFERRED_OVERRIDES = (ROOT / 'reference' / 'ghidra' / 'Ekd5'
                      / 'signature-overrides-inferred.tsv')
CALLS = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'calls.tsv'
FUNCTIONS = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'functions.tsv'
TEXT_ASM = ROOT / 'reference' / 'recovered' / 'Ekd5' / 'text.asm'

ABSOLUTE_ADDRESS = re.compile(
    r'\[(?:[A-Za-z0-9_]+:)?0x([0-9A-Fa-f]+)\]',
    re.IGNORECASE)

# These host-facing entries must be discoverable by readable names. Their
# original addresses remain in the ledger and in the generated evidence
# comments; no executable export or declaration uses an address as identity.
READABLE_FUNCTION_NAMES = {
    '004817e0': 'crt_program_entry',
    '004755b4': 'run_game_application',
    '00475264': 'create_game_main_window',
    '00474e57': 'game_main_window_procedure',
}


@lru_cache(maxsize=1)
def byte_global_addresses():
    '''Return absolute globals whose every instruction access is byte-sized.

    Ghidra labels packed-byte globals as 32-bit data. The recovered assembly
    is authoritative: an address may use ``u8`` storage only when no explicit
    or implicit wider absolute access exists. This is required for adjacent
    map dimensions such as 0x004b422c and 0x004b422d.
    '''
    byte_addresses = set()
    all_addresses = set()
    text = TEXT_ASM.read_text(encoding='utf-8')
    for line in text.splitlines():
        matches = list(ABSOLUTE_ADDRESS.finditer(line))
        if not matches:
            continue
        byte_match = re.search(
            r'\bbyte\s+ptr\s+\[(?:[A-Za-z0-9_]+:)?0x([0-9A-Fa-f]+)\]',
            line, re.IGNORECASE)
        byte_address = (int(byte_match.group(1), 16)
                        if byte_match else None)
        for match in matches:
            address = int(match.group(1), 16)
            all_addresses.add(address)
            if address == byte_address:
                byte_addresses.add(address)
    return frozenset(byte_addresses - (all_addresses - byte_addresses))

GHIDRA_TYPE_NAMES = {
    'tagDRAWTEXTPARAMS': 'DRAWTEXTPARAMS',
    'tagMSG': 'MSG',
    'tagPAINTSTRUCT': 'PAINTSTRUCT',
    'tagPALETTEENTRY': 'PALETTEENTRY',
    'tagPOINT': 'POINT',
    'tagRECT': 'RECT',
    'tagSIZE': 'SIZE',
    'tagTEXTMETRICA': 'TEXTMETRICA',
    '_WIN32_FIND_DATAA': 'WIN32_FIND_DATAA',
    '_OSVERSIONINFOA': 'OSVERSIONINFOA',
    '_cpinfo': 'CPINFO',
    'int3': 'u24',
    'uint3': 'u24',
}

FIELD = re.compile(
    r'\b([A-Za-z_][A-Za-z0-9_]*(?:\[[^\]\n]+\])?)\._(\d+)_(\d+)_')
FIELD_ASSIGNMENT = re.compile(
    r'^(\s*)([A-Za-z_][A-Za-z0-9_]*(?:\[[^\]\n]+\])?)'
    r'\._(\d+)_(\d+)_\s*=\s*(.*);(\s*)$')
POINTER_GLOBALS = {
    'DAT_00496f60': 'u8',
    'DAT_00497aec': 'u8',
    'DAT_004b2c34': 'u8',
    'DAT_004b7510': 'int',
    'DAT_004bcbb8': 'u8',
    'DAT_004bcc98': 'char',
    'PTR_DAT_00491590': 'u8',
    'DAT_004bd888': 'byte',
    'DAT_004bd88c': 'int',
    'DAT_004bd890': 'int',
    'DAT_004bd780': 'u32', 
}
CALLBACK_GLOBALS = {
    'DAT_004bc010', 'DAT_004bcbf0', 'DAT_004bcc48', 'DAT_004bccac',
    'DAT_004bccb0', 'DAT_004bd008', 'DAT_004bd024', 'DAT_004bd028',
    'DAT_004bd02c', 'DAT_004bd894',
}
KNOWN_BYTE_GLOBALS = {
    'DAT_004b1b28',
}
DUPLICATE_NAMES = {
    '0046341d': 'MoveToXY_0046341d',
    '004827de': '_abort_004827de',
    '00483e80': '_abort_00483e80',
}


def load_native_function_names():
    addresses_by_name = {}
    with FUNCTIONS.open(encoding='utf-8', newline='') as stream:
        reader = csv.DictReader(stream, delimiter='\t')
        for row in reader:
            name = row.get('name', '').strip()
            address = row.get('address', '').strip().lower().removeprefix('0x').zfill(8)
            if name:
                addresses_by_name.setdefault(name, set()).add(address)
    # A name is safe to recover only when every body carrying that name has the
    # same entry address. Ghidra exposes several duplicate aliases this way.
    return {
        name: next(iter(addresses))
        for name, addresses in addresses_by_name.items()
        if len(addresses) == 1
    }


NATIVE_FUNCTION_NAMES = load_native_function_names()


def replace_cpp_symbols(text, caller_address):
    def replacement(symbol):
        address = NATIVE_FUNCTION_NAMES.get(symbol.rsplit('::', 1)[-1])
        if address is None:
            address = NATIVE_FUNCTION_NAMES.get(symbol)
        if address is None:
            return f'GhidraMethod_{caller_address}'
        return f'Native_{address}'

    # Ghidra's source excerpts spell the concrete MSVC templates as `<>`.
    # The corresponding body names in functions.tsv include the same marker.
    text = re.sub(r'(?<![A-Za-z0-9_])(?:~|_String_val|_Vector_val)<>',
                  lambda match: replacement(match.group(0)), text)
    return re.sub(r'\b(?:[A-Za-z_]\w*::)+[A-Za-z_~]\w*',
                  lambda match: replacement(match.group(0)), text)


def load_overrides(path):
    result = {}
    if not path.exists():
        return result
    with path.open(encoding='utf-8', newline='') as stream:
        reader = csv.DictReader(stream, delimiter='\t')
        required = {'address', 'return_type', 'calling_convention', 'evidence'}
        if not required.issubset(reader.fieldnames or []):
            raise ValueError(f'{path}: missing required columns')
        for row in reader:
            address = row['address'].strip().lower().removeprefix('0x').zfill(8)
            if address in result:
                raise ValueError(f'{path}: duplicate address {address}')
            result[address] = row
    return result


def normalize_types(text):
    for old, new in GHIDRA_TYPE_NAMES.items():
        text = re.sub(rf'\b{old}\b', new, text)
    return text


VSprintf_STACK_START = re.compile(
    r'wvsprintfA\([^;\n]*?&stack0x([0-9A-Fa-f]+)\);')


def recover_vsprintf_variadic(header, body):
    '''Restore wrappers that forward their native variadic arguments.

    Ghidra exposes the hidden x86 argument block as ``&stack0x...``. Passing
    that address as an integer to wvsprintfA is incorrect because the API
    expects a va_list. The stack offset also identifies how many named
    parameters precede the ellipsis: the first vararg follows them at
    [ebp+8]. Recover one real C variadic function for each matching wrapper.
    '''
    matches = list(VSprintf_STACK_START.finditer(body))
    if not matches:
        return header, body
    offsets = {int(match.group(1), 16) for match in matches}
    if len(offsets) != 1:
        raise ValueError(f'conflicting variadic stack offsets: {offsets}')
    offset = next(iter(offsets))
    if offset < 8 or (offset - 4) % 4 != 0:
        raise ValueError(f'invalid x86 variadic stack offset 0x{offset:x}')
    # Ghidra names stack slots relative to the return address: the first named
    # argument is stack0x00000004 and the first vararg is the offset supplied
    # to wvsprintfA below.
    named_count = (offset - 4) // 4

    open_paren = header.find('(')
    close_paren = header.rfind(')')
    if open_paren < 0 or close_paren <= open_paren:
        raise ValueError(f'cannot parse variadic function header: {header}')
    parameters = [item.strip() for item in
                  header[open_paren + 1:close_paren].split(',')
                  if item.strip()]
    if len(parameters) != named_count:
        raise ValueError(
            f'variadic offset expects {named_count} named parameters, '
            f'header has {len(parameters)}: {header}')
    last_parameter = parameters[-1]
    name_match = re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*$', last_parameter)
    if not name_match:
        raise ValueError(f'cannot parse last variadic parameter: {last_parameter}')
    last_name = name_match.group(1)
    header = header[:close_paren].rstrip() + ', ...' + header[close_paren:]

    body = VSprintf_STACK_START.sub(
        lambda match: match.group(0).replace(
            '&stack0x' + match.group(1), 'GhidraFormatArguments'),
        body)
    brace = body.find('{')
    if brace < 0:
        raise ValueError('variadic function body has no opening brace')
    declarations = (
        '\n  va_list GhidraFormatArguments;'
        f'\n  va_start(GhidraFormatArguments, {last_name});')
    body = body[:brace + 1] + declarations + body[brace + 1:]

    return_pattern = re.compile(
        r'(?m)^([ \t]*)return(?:\s+([^;\n]+))?;')
    body, return_count = return_pattern.subn(
        lambda match: (f'{match.group(1)}va_end(GhidraFormatArguments);\n'
                       f'{match.group(1)}return'
                       + (f' {match.group(2)}' if match.group(2) else '')
                       + ';'),
        body)
    if return_count == 0:
        closing = body.rfind('}')
        if closing < 0:
            raise ValueError('variadic function body has no closing brace')
        body = (body[:closing] + '  va_end(GhidraFormatArguments);\n'
                + body[closing:])
    return header, body


def sanitize_ghidra_symbols(text):
    text = re.sub(
        r'switchD_[A-Za-z0-9_]+::switchdataD_([0-9A-Fa-f]{8})',
        lambda match: 'GHIDRA_SWITCHDATA_' + match.group(1), text)
    def sanitize_string_name(match):
        return re.sub(r'[<>?@$]', '_', match.group(0))
    return re.sub(r'\bs_[A-Za-z0-9_<>?@$]+_[0-9A-Fa-f]{8}\b',
                  sanitize_string_name, text)


def read_field(match):
    base, offset, width = match.group(1), int(match.group(2)), int(match.group(3))
    if offset + width > 8:
        raise ValueError(f'field extends past 64 bits: {match.group(0)}')
    if re.match(r'(?:_?s_|PTR_)', base):
        return f'GHIDRA_READ_MEMORY_BITS({base},{offset},{width})'
    return f'GHIDRA_READ_BITS({base},{offset},{width})'


def convert_field_assignment(line):
    match = FIELD_ASSIGNMENT.match(line)
    if not match:
        return FIELD.sub(read_field, line)
    indent, base, offset, width, rhs, trailing = match.groups()
    rhs = FIELD.sub(read_field, rhs)
    return (
        f'{indent}GHIDRA_WRITE_BITS({base},{offset},{width},({rhs}));'
        f'{trailing}'
    )


def convert_field_assignments_balanced(body):
    lhs = re.compile(
        r'([A-Za-z_][A-Za-z0-9_]*(?:\[[^\]\n]+\])?)'
        r'\._(\d+)_(\d+)_\s*=\s*')
    search_from = 0
    while True:
        match = lhs.search(body, search_from)
        if not match:
            return body
        depth = 0
        quote = None
        escaped = False
        end = None
        for index in range(match.end(), len(body)):
            char = body[index]
            if quote:
                if escaped:
                    escaped = False
                elif char == chr(92):
                    escaped = True
                elif char == quote:
                    quote = None
                continue
            if char in chr(39) + chr(34):
                quote = char
            elif char in '([{':
                depth += 1
            elif char in ')]}':
                depth -= 1
            elif depth == 0 and char in ',;':
                end = index
                break
        if end is None:
            return body
        base, offset, width = match.groups()
        rhs = FIELD.sub(read_field, body[match.end():end])
        delimiter = body[end]
        macro = 'GHIDRA_ASSIGN_BITS' if delimiter == ',' else 'GHIDRA_WRITE_BITS'
        replacement = f'{macro}({base},{offset},{width},({rhs})){delimiter}'
        body = body[:match.start()] + replacement + body[end + 1:]
        search_from = match.start() + len(replacement)


def convert_multiline_field_assignments(body):
    return convert_field_assignments_balanced(body)


def cast_callback_arguments(body):
    casts = (
        ('CreateDialogParamA', 'DLGPROC'),
        ('DialogBoxParamA', 'DLGPROC'),
        ('SetWindowsHookExA', 'HOOKPROC'),
        ('EnumWindows', 'WNDENUMPROC'),
        ('EnumThreadWindows', 'WNDENUMPROC'),
        ('CreateThread', 'LPTHREAD_START_ROUTINE'),
        ('FUN_0047c2aa', 'LPTHREAD_START_ROUTINE'),
    )
    result = []
    for line in body.splitlines():
        for function, callback_type in casts:
            if function in line:
                line = re.sub(r'(?<=[,(])(\s*)(FUN_[A-Za-z0-9_]+)',
                              rf'\1({callback_type})\2', line, count=1)
                if function == 'EnumThreadWindows':
                    line = re.sub(
                        r'(EnumThreadWindows\([^,]+,\s*)(?!\()([^,]+)(,)',
                        rf'\1({callback_type})\2\3', line, count=1)
                break
        line = re.sub(
            r'(\b\w+\.lpfnWndProc\s*=\s*)(FUN_[A-Za-z0-9_]+)',
            r'\1(WNDPROC)\2', line)
        result.append(line)
    return '\n'.join(result)


def clean_header(header, address, overrides):
    header = header.replace('Catch@', 'Catch_')
    header = replace_cpp_symbols(header, address)
    header = header.replace('DdeClientTransaction', 'Ghidra_DdeClientTransaction')
    header = header.replace('RtlUnwind', 'Ghidra_RtlUnwind')
    header = re.sub(r'\bthis\b', 'self', header)
    header = header.replace('__thiscall', '__fastcall')
    header = header.replace('undefined1', 'u8')
    header = header.replace('undefined2', 'u16')
    header = header.replace('undefined3', 'u24')
    header = header.replace('undefined4', 'u32')
    header = header.replace('undefined8', 'u64')
    header = header.replace('undefined', 'u8')
    header = normalize_types(header)
    header = re.sub(r'^void\s+(__CallSettingFrame_12\s*\()', r'u32 \1', header)
    header = re.sub(r'\s+', ' ', header).strip()
    if address == '00480fbd':
        header = header.replace('__fastcall ', '__stdcall ', 1)
    if address == '00482720':
        header = header.replace('u32 __CallSettingFrame_12', 'u32 __stdcall __CallSettingFrame_12', 1)
    override = overrides.get(address.lower())
    if override:
        function_match = re.search(r'\b(FUN_[A-Za-z0-9_]+)\s*\(', header)
        if not function_match:
            raise ValueError(f'{address}: override target is not a FUN_ function')
        return_type = override['return_type'].strip()
        convention = override['calling_convention'].strip()
        convention_text = f' {convention}' if convention else ''
        header = (
            return_type + convention_text + ' '
            + header[function_match.start(1):]
        )
    return header


def split_record(path, overrides):
    text = path.read_text(encoding='utf-8')
    brace = text.find('\n{\n')
    if brace < 0:
        raise ValueError(f'{path.name}: function body not found')
    start = text.rfind('\n\n', 0, brace) + 2
    header = clean_header(text[start:brace], path.stem, overrides)
    return header, header + text[brace:]


@lru_cache(maxsize=1)
def load_native_instructions():
    instructions = {}
    pattern = re.compile(r'^\s*DB\b.*;\s*([0-9A-Fa-f]{8})\s+(.*)$')
    for line in TEXT_ASM.read_text(encoding='utf-8').splitlines():
        match = pattern.match(line)
        if match:
            instructions[int(match.group(1), 16)] = match.group(2).strip()
    return instructions


def native_tail_call_preserves_eax(address):
    '''Return true only for a straight-line wrapper whose final call result
    remains in EAX until RET. This is deliberately narrow: branchy functions
    require per-path analysis instead of this mechanical proof.'''
    instructions = load_native_instructions()
    native_address = int(address, 16) - 0x00400000
    ordered = []
    cursor = native_address
    while cursor in instructions:
        instruction = instructions[cursor]
        ordered.append(instruction)
        opcode = instruction.split(None, 1)[0].lower()
        if opcode == 'ret' or instruction.lower().startswith('ret '):
            break
        if opcode in {'jmp', 'je', 'jne', 'jz', 'jnz', 'ja', 'jae', 'jb',
                      'jbe', 'jg', 'jge', 'jl', 'jle', 'jo', 'jno', 'js',
                      'jns', 'jp', 'jnp', 'jcxz', 'jecxz'}:
            return False
        cursor += 1
        while cursor not in instructions and cursor < native_address + 0x400:
            cursor += 1
        if cursor >= native_address + 0x400:
            return False
    else:
        return False

    call_indexes = [index for index, item in enumerate(ordered)
                    if item.lower().startswith('call ')]
    if len(call_indexes) != 1 or call_indexes[0] >= len(ordered) - 1:
        return False
    for instruction in ordered[call_indexes[0] + 1:-1]:
        lowered = instruction.lower()
        if lowered in {'nop', 'leave', 'mov esp, ebp'}:
            continue
        if lowered.startswith('add esp, '):
            continue
        if lowered.startswith('pop '):
            if lowered[4:].strip() in {'eax', 'rax'}:
                return False
            continue
        return False
    return True


def repair_nonvoid_tail_call(body, address):
    '''Preserve the native EAX return when Ghidra emitted a non-void wrapper
    as `call(...); return;`. The assembly walk above is the semantic proof.'''
    header = body.split('{', 1)[0]
    name = function_name(header)
    declaration = header[:header.find(name)]
    if re.search(r'\bvoid\b', declaration):
        return body
    match = re.search(
        r'(?m)^([ \t]+)([A-Za-z_][A-Za-z0-9_]*)\(([^\n;]*)\);\n'
        r'([ \t]*)return;\n(}\s*)$', body)
    if not match or not native_tail_call_preserves_eax(address):
        return body
    indent, callee, arguments, return_indent, closing = match.groups()
    return (body[:match.start()] + f'{indent}return {callee}({arguments});\n'
            + return_indent + closing)


STACK_LOCAL_NAME = re.compile(
    r'^(?:local|[a-z]{1,3}Stack)_([0-9A-Fa-f]+)$')
STACK_LOCAL_DECL = re.compile(
    r'^(\s*)([A-Za-z_][A-Za-z0-9_]*(?:\s+[A-Za-z_][A-Za-z0-9_]*)*'
    r'(?:\s*\*+)?)\s*(?<![A-Za-z0-9_])([A-Za-z_][A-Za-z0-9_]*)'
    r'\s*((?:\[[^\]\n]+\])*)\s*;\s*$')
NOT_A_DECLARATION = {
    'break', 'case', 'continue', 'default', 'do', 'else', 'for', 'goto',
    'if', 'return', 'switch', 'while'
}


def use_byte_addresses_for_global_arithmetic(body):
    '''Retain Ghidra's byte offsets for &DAT_x + offset expressions.

    Generated global macros expose scalar storage as u32 lvalues. Applying C
    pointer arithmetic directly to &DAT_x therefore scales byte offsets by
    four. Array-style (&DAT_x)[index] accesses remain unchanged.
    '''
    pattern = re.compile(r'&_?DAT_([0-9A-Fa-f]{8})(?=\s*\+)')
    return pattern.sub(
        lambda match:
            '(u8 *)GHIDRA_IMAGE_ADDRESS(0x'
            + match.group(1).lower() + 'u)',
        body)


OVERLAPPING_GLOBAL_FIELD = re.compile(
    r'\(&_?DAT_([0-9A-Fa-f]{8})\)\[([^\]\n]+)\]')


def use_byte_addresses_for_overlapping_global_fields(body):
    '''Recover byte offsets used to assemble adjacent global fields.

    Ghidra sometimes emits four overlapping field writes such as
    (&DAT_004b9548)[i], (&DAT_004b954a)[i], (&DAT_004b9549)[i], and
    (&DAT_004b954b)[i], where i advances by four. The native instructions add
    i directly to each byte address. Compiling the scalar DAT macro with C
    subscripting scales i by four and overwrites unrelated globals.
    '''
    groups = {}
    for match in OVERLAPPING_GLOBAL_FIELD.finditer(body):
        key = match.group(2).strip()
        groups.setdefault(key, set()).add(int(match.group(1), 16))
    byte_fields = set()
    for key, addresses in groups.items():
        for address in addresses:
            if any(0 < abs(address - other) < 4 for other in addresses):
                byte_fields.add((key, address))
    if not byte_fields:
        return body

    def replace(match):
        address = int(match.group(1), 16)
        index = match.group(2)
        if (index.strip(), address) not in byte_fields:
            return match.group(0)
        return ('((u8 *)GHIDRA_IMAGE_ADDRESS(0x'
                + format(address, '08x') + 'u))[' + index + ']')

    return OVERLAPPING_GLOBAL_FIELD.sub(replace, body)


def preserve_ghidra_stack_layout(body, address):
    '''Keep Ghidra's fake stack variables at their native relative offsets.

    Ghidra emits adjacent frame slots as unrelated locals such as local_408
    and uStack_407. Once an address is taken, the compiler may otherwise place
    those objects non-contiguously and external APIs overwrite unrelated
    storage. A byte arena plus offset-based lvalue macros preserves aliasing.
    '''
    lines = body.splitlines()
    declarations = []
    for index, line in enumerate(lines):
        match = STACK_LOCAL_DECL.match(line)
        if not match:
            continue
        if match.group(2).split()[0].lower() in NOT_A_DECLARATION:
            continue
        name = match.group(3)
        stack_name = STACK_LOCAL_NAME.match(name)
        if not stack_name:
            continue
        declarations.append((index, name, int(stack_name.group(1), 16),
                             match.group(2).strip(), match.group(4)))
    if not declarations:
        return body

    highest = max(item[2] for item in declarations)
    lowest = min(item[2] for item in declarations)
    arena_name = f'GhidraLocals_{address}'
    lowest_sizes = [
        f'sizeof({type_text}{array_suffix})'
        for _, _, offset, type_text, array_suffix in declarations
        if offset == lowest
    ]
    tail_size = lowest_sizes[0]
    for candidate in lowest_sizes[1:]:
        tail_size = f'({tail_size} > {candidate} ? {tail_size} : {candidate})'
    definitions = [
        f'  u8 {arena_name}[0x{highest - lowest:x} + {tail_size}];'
    ]
    for _, name, offset, type_text, array_suffix in sorted(
            declarations, key=lambda item: item[2], reverse=True):
        delta = highest - offset
        if array_suffix:
            expression = (f'(*(%s (*)%s)(%s + 0x%x))'
                          % (type_text, array_suffix, arena_name, delta))
        else:
            expression = f'(*(%s *)(%s + 0x%x))' % (
                type_text, arena_name, delta)
        definitions.append(f'#define {name} {expression}')

    remove = {item[0] for item in declarations}
    for index in remove:
        lines[index] = ''
    brace = next((index for index, line in enumerate(lines) if '{' in line), -1)
    if brace < 0 or not lines or '}' not in lines[-1]:
        raise ValueError(f'{address}: cannot place preserved stack arena')
    lines[brace + 1:brace + 1] = definitions
    lines[-1:-1] = [f'#undef {name}' for _, name, _, _, _ in declarations]
    return '\n'.join(lines) + ('\n' if body.endswith('\n') else '')


def convert(body, address):
    if address == '00425c60':
        header = '__declspec(noinline) ' + body.split('{', 1)[0].strip()
        return (
            header + ' {\n'
            '  static const u32 application_cursors[12] = {\n'
            '    0x7b, 0x7f, 0x79, 0x78, 0x7a, 0x75,\n'
            '    0x76, 0x74, 0x73, 0x77, 0x7d, 0x7e\n'
            '  };\n'
            '  static const u32 system_cursors[12] = {\n'
            '    0x7f00, 0x7f01, 0x7f02, 0x7f03, 0x7f04, 0x7f82,\n'
            '    0x7f83, 0x7f84, 0x7f85, 0x7f86, 0x7f88, 0x7f8a\n'
            '  };\n'
            '  unsigned index;\n'
            '  u32 result = 1;\n'
            '  GhidraTrace(0x00425c60u);\n'
            '  GhidraTraceFrame(0x00425c60u, "entry");\n'
            '  for (index = 0; index < 12; ++index) {\n'
            '    (&DAT_00497ff0)[index] = (u32)GhidraLoadCursorA(\n'
            '        DAT_004b6a60, (LPCSTR)(uintptr_t)application_cursors[index]);\n'
            '    GhidraTraceProbe("after-load-cursor");\n'
            '    if ((&DAT_00497ff0)[index] == 0) {\n'
            '      result = 0;\n'
            '      goto done;\n'
            '    }\n'
            '  }\n'
            '  for (index = 0; index < 12; ++index) {\n'
            '    (&DAT_00497ff0)[index + 12] = (u32)GhidraLoadCursorA(\n'
            '        NULL, (LPCSTR)(uintptr_t)system_cursors[index]);\n'
            '    if ((&DAT_00497ff0)[index + 12] == 0) {\n'
            '      result = 0;\n'
            '      goto done;\n'
            '    }\n'
            '  }\n'
            'done:\n'
            '  GhidraTraceFrame(0x00425c60u, "return");\n'
            '  return result;\n'
            '}\n'
        )
    if address == '00482890':
        header = body.split('{', 1)[0].strip()
        return (
            header + ' {\n'
            '  GhidraTrace(0x00482890u);\n'
            '  return (u32)FUN_004828b0(param_1, DAT_004bd00c);\n'
            '}\n'
        )
    if address == '00482900':
        header = body.split('{', 1)[0].strip()
        return (
            header + ' {\n'
            '  GhidraTrace(0x00482900u);\n'
            '  const u32 blocks = (param_1 + 0xfu) >> 4;\n'
            '  const u32 bytes = (param_1 + 0xfu) & 0xfffffff0u;\n'
            '  int *block;\n'
            '  if (bytes <= DAT_0049158c) {\n'
            '    block = FUN_00484200(blocks);\n'
            '    if (block != NULL) return (u32)block;\n'
            '  }\n'
            '  return (u32)HeapAlloc(DAT_004bd764, 0, bytes);\n'
            '}\n'
        )
    if address == '0047ec2b':
        header = body.split('{', 1)[0].strip()
        return (
            header + ' {\n'
            '  GhidraTrace(0x0047ec2bu);\n'
            '  RECT work_area;\n'
            '  int width;\n'
            '  int height;\n'
            '  if (!SystemParametersInfoA(SPI_GETWORKAREA, 0, &work_area, 0)) {\n'
            '    width = GetSystemMetrics(SM_CXSCREEN);\n'
            '    height = GetSystemMetrics(SM_CYSCREEN);\n'
            '  } else {\n'
            '    width = work_area.right;\n'
            '    height = work_area.bottom;\n'
            '  }\n'
            '  *param_1 = width;\n'
            '  *param_2 = height - (GetSystemMetrics(SM_CYCAPTION) +\n'
            '                       GetSystemMetrics(SM_CYSIZEFRAME));\n'
            '}\n'
        )
    if address == '00480bd0':
        header = '__declspec(naked) ' + body.split('{', 1)[0].strip()
        return (
            header + ' {\n'
            '  /* The native body is an exception-dispatch tail splice, not a\n'
            '     lock operation. Ghidra misread its pop/xchg/jmp sequence. */\n'
            '  __asm {\n'
            '    pop eax\n'
            '    pop ecx\n'
            '    xchg dword ptr [esp], eax\n'
            '    jmp eax\n'
            '  }\n'
            '}\n'
        )
    if address == '00480fbd':
        header = '__declspec(naked) ' + body.split('{', 1)[0].strip()
        return (
            header + ' {\n'
            '  /* __NLG_Notify1: preserve its native register-context capture. */\n'
            '  __asm {\n'
            '    push ebx\n'
            '    push ecx\n'
            '    mov ebx, dword ptr [GhidraImageBase]\n'
            '    mov dword ptr [ebx + 0x8f308], ecx\n'
            '    mov dword ptr [ebx + 0x8f304], eax\n'
            '    mov dword ptr [ebx + 0x8f30c], ebp\n'
            '    pop ecx\n'
            '    pop ebx\n'
            '    ret 4\n'
            '  }\n'
            '}\n'
        )
    if address == '00482720':
        header = '__declspec(naked) ' + body.split('{', 1)[0].strip()
        return (
            header + ' {\n'
            '  /* Exact native ABI for __CallSettingFrame@12. The callback is\n'
            '     [ebp+8]; __NLG_Notify1 records the caller exception context. */\n'
            '  __asm {\n'
            '    push ebp\n'
            '    mov ebp, esp\n'
            '    sub esp, 4\n'
            '    push ebx\n'
            '    push ecx\n'
            '    mov eax, dword ptr [ebp + 0xc]\n'
            '    add eax, 0xc\n'
            '    mov dword ptr [ebp - 4], eax\n'
            '    mov eax, dword ptr [ebp + 8]\n'
            '    push ebp\n'
            '    push dword ptr [ebp + 0x10]\n'
            '    mov ecx, dword ptr [ebp + 0x10]\n'
            '    mov ebp, dword ptr [ebp - 4]\n'
            '    call Native_00480fbd\n'
            '    push esi\n'
            '    push edi\n'
            '    call eax\n'
            '    pop edi\n'
            '    pop esi\n'
            '    mov ebx, ebp\n'
            '    pop ebp\n'
            '    mov ecx, dword ptr [ebp + 0x10]\n'
            '    push ebp\n'
            '    mov ebp, ebx\n'
            '    cmp ecx, 0100h\n'
            '    jne notify_done\n'
            '    mov ecx, 2\n'
            '  notify_done:\n'
            '    push ecx\n'
            '    call Native_00480fbd\n'
            '    pop ebp\n'
            '    pop ecx\n'
            '    pop ebx\n'
            '    leave\n'
            '    ret 0xc\n'
            '  }\n'
            '}\n'
        )
    body = body.replace('Catch@', 'Catch_')
    body = sanitize_ghidra_symbols(body)
    body = replace_cpp_symbols(body, address)
    body = body.replace('DdeClientTransaction', 'Ghidra_DdeClientTransaction')
    body = body.replace('RtlUnwind', 'Ghidra_RtlUnwind')
    body = body.replace('LoadCursorA(', 'GhidraLoadCursorA(')
    body = body.replace('GetModuleHandleA(', 'GhidraGetModuleHandleA(')
    body = body.replace('MessageBoxA(', 'GhidraMessageBoxA(')
    body = body.replace('DialogBoxParamA(', 'GhidraDialogBoxParamA(')
    body = body.replace('CreateDialogParamA(', 'GhidraCreateDialogParamA(')
    body = re.sub(r'\bthis\b', 'self', body)
    body = body.replace('__thiscall', '__fastcall')
    body = body.replace('int3()', 'GhidraTrap()')
    body = re.sub(r'&LAB_[A-Za-z0-9_]+',
                  'GHIDRA_UNRESOLVED_LABEL_POINTER', body)
    body = re.sub(
        r'&stack0x([0-9A-Fa-f]+)',
        lambda match: f'GHIDRA_STACK_ARGUMENT(0x{int(match.group(1), 16):x}u)',
        body)
    body = re.sub(r'\b_local_', 'local_', body)
    body = re.sub(r'\b_param_', 'param_', body)
    for width, name in ((8, 'u64'), (4, 'u32'), (3, 'u24'), (2, 'u16'), (1, 'u8')):
        body = body.replace(f'undefined{width}', name)
    body = body.replace('undefined', 'u8')
    body = re.sub(r'\bcode \*', 'NativeFunction ', body)
    body = body.replace('(code *)', '(NativeFunction)')
    body = normalize_types(body)
    body = convert_multiline_field_assignments(body)
    body = '\n'.join(convert_field_assignment(line) for line in body.splitlines())
    body = re.sub(r'^(\s*[A-Za-z_][A-Za-z0-9_]*:)\s*\n(\s*})',
                  r'\1 ;\n\2', body, flags=re.MULTILINE)
    body = re.sub(r'&(GHIDRA_SWITCHDATA_[A-Za-z0-9_]+)', r'\1', body)
    body = re.sub(r'switch\s*\(([^\n{}]+)\)\s*\{',
                  r'switch((uintptr_t)(\1)) {', body)
    body = re.sub(r'case\s+\([^)\n]*\*[^)\n]*\)\s*(0[xX][0-9A-Fa-f]+)\s*:',
                  r'case \1:', body)
    body = cast_callback_arguments(body)
    body = re.sub(
        r'ChildWindowFromPoint\(([^,\n]+),([^\n;]+)\)',
        r'GhidraChildWindowFromPoint(\1,\2)', body)
    body = re.sub(
        r'GhidraChildWindowFromPoint\(([^,\n]+),\(POINT\)0x0\)',
        r'GhidraChildWindowFromPoint(\1,0u)', body)
    body = body.replace('(FARPROC)0x0', '(NativeFunction)0x0')
    body = re.sub(
        r'((?:DAT_[0-9A-Fa-f]{8})\s*=\s*)(GetProcAddress\([^;]+\));',
        r'\1(NativeFunction)\2;', body)
    if address == '00475264':
        body = body.replace(
            '  int local_5c;\n  int local_58;\n  int local_54;\n  int local_50;\n',
            '  RECT local_5c;\n')
        body = body.replace('(local_54 - local_5c)',
                            '(local_5c.right - local_5c.left)')
        body = body.replace('(local_50 - local_58)',
                            '(local_5c.bottom - local_5c.top)')
        body = body.replace('local_54', 'local_5c.right')
        body = body.replace('local_58', 'local_5c.top')
        body = body.replace('local_50', 'local_5c.bottom')
        body = body.replace('local_5c.right - local_5c,',
                            'local_5c.right - local_5c.left,')
        body = body.replace('local_5c.right - local_5c >>',
                            'local_5c.right - local_5c.left >>')
        for call, phase in (
            ('local_14 = FindWindowA(&DAT_0048e848,(LPCSTR)0x0);',
             'after-find-window'),
            ('FUN_0047ec2b(&local_c,&local_8);',
             'after-47ec2b'),
            ('FUN_0047b410(local_48,local_10);',
             'after-47b410'),
        ):
            body = body.replace(
                call, call + f'\n        GhidraTraceProbe("{phase}");')
        body = body.replace(
            'SystemParametersInfoA(0x30,0,&local_5c,0);',
            'SystemParametersInfoA(0x30,0,&local_5c,0);\n'
            '        GhidraTraceProbe("after-spi");')
        create_window = (
            'DAT_004b6a68 = CreateWindowExA(0,&DAT_0048e848,&DAT_0048e848,'
            '0x23f0000,-0x80000000,-0x80000000\n'
            '                                     ,-0x80000000,-0x80000000,'
            '(HWND)0x0,(HMENU)0x0,param_1,\n'
            '                                     (LPVOID)0x0);')
        body = body.replace(
            create_window,
            create_window + '\n        GhidraTraceProbe("after-create-window");')
        for call, phase in (
            ('FUN_0047ca88(DAT_004b6a68,local_68,local_6c,1);',
             'after-47ca88'),
            ('FUN_0047b739(local_54 - local_5c,local_50 - local_58);',
             'after-47b739'),
            ('FUN_0047cae3(0);',
             'after-47cae3'),
            ('FUN_0047ec82(DAT_0048e858,local_70 + -0x28,0);',
             'before-second-47ec82'),
        ):
            body = body.replace(
                call, call + f'\n        GhidraTraceProbe("{phase}");')
        body = body.replace(
            'FUN_0047ec82(DAT_0048e858,local_70 + -0x28,0);',
            'GhidraTraceProbe("before-first-47ec82");\n'
            '        FUN_0047ec82(DAT_0048e858,local_70 + -0x28,0);\n'
            '        GhidraTraceProbe("after-47ec82");')
        body = body.replace(
            'iVar4 = FUN_00425c60();',
            'GhidraProbeAddress = (uintptr_t)_AddressOfReturnAddress();\n'
            '        GhidraTraceProbe("before-cursor-call");\n'
            '        iVar4 = FUN_00425c60();\n'
            '        GhidraTraceProbe("after-cursor-call");\n'
            '        GhidraTraceFrame(0x00475264u, "cursor-return");')
    if address == '004755b4':
        body = body.replace(
            'iVar1 = FUN_00475264(param_1,param_2);',
            'iVar1 = FUN_00475264(param_1,param_2);\n'
            '  GhidraTraceFrame(0x004755b4u, "window-return");')
    if address == '004817e0':
        body = body.replace(
            'UVar5 = FUN_004755b4(pHVar4,iVar3);',
            'UVar5 = FUN_004755b4(pHVar4,iVar3);\n'
            '  GhidraTraceFrame(0x004817e0u, "winmain-return");')
    if address == '0047ec82':
        body = body.replace(
            'BVar1 = SystemParametersInfoA(0x30,0,&local_20,0);',
            'GhidraTraceProbe("47ec82-before-spi");\n'
            '    BVar1 = SystemParametersInfoA(0x30,0,&local_20,0);\n'
            '    GhidraTraceProbe("47ec82-after-spi");')
        body = body.replace(
            'SetWindowPos((HWND)(&DAT_004bbe80)[DAT_004bd044],(HWND)0x0,0,0,iVar2,param_2,6);',
            'GhidraTraceProbe("47ec82-before-setwindowpos");\n'
            '      SetWindowPos((HWND)(&DAT_004bbe80)[DAT_004bd044],(HWND)0x0,0,0,iVar2,param_2,6);\n'
            '      GhidraTraceProbe("47ec82-after-setwindowpos");')
        body = body.replace(
            'GetClientRect((HWND)(&DAT_004bbe80)[DAT_004bd044],&local_20);',
            'GetClientRect((HWND)(&DAT_004bbe80)[DAT_004bd044],&local_20);\n'
            '      GhidraTraceProbe("47ec82-after-getclientrect");')
        body = body.replace(
            'GetWindowRect((HWND)(&DAT_004bbe80)[DAT_004bd044],&local_20);',
            'GetWindowRect((HWND)(&DAT_004bbe80)[DAT_004bd044],&local_20);\n'
            '    GhidraTraceProbe("47ec82-after-getwindowrect");')
        body = body.replace(
            'MoveWindow((HWND)(&DAT_004bbe80)[DAT_004bd044],local_20.left,local_20.top,iVar2,nHeight,1);',
            'MoveWindow((HWND)(&DAT_004bbe80)[DAT_004bd044],local_20.left,local_20.top,iVar2,nHeight,1);\n'
            '    GhidraTraceProbe("47ec82-after-movewindow");')
    if address == '0047eac4':
        body = body.replace(
            'if (BVar1 != 0) {',
            'if (BVar1 != 0) {\n'
            '    GhidraTraceMessage(local_20.hwnd,local_20.message,'
            'local_20.wParam,local_20.lParam);')
    if address == '0047eaf5':
        # Ghidra's extraout_var models the unknown high 24 bits of EAX after a
        # byte-returning call. FUN_0047ea6a returns a full 0/1 boolean in EAX
        # (0047EA6F xor eax,eax; 0047EA77 setne al), so testing the byte is
        # exactly the native test eax,eax at 0047EB79.
        body = body.replace(
            'CONCAT31(extraout_var,bVar1) != 0', 'bVar1 != 0')
    if address == '0046d22e':
        for offset in (8, 0xc, 0x14, 0x10, 0x20, 0x18, 0x1c):
            literal = str(offset) if offset < 10 else f'{offset:#x}'
            body = body.replace(
                f'(**(NativeFunction *)(*(int *)self + {literal}))()',
                f'GhidraVirtualCall0(self, {offset:#x})')
        body = body.replace(
            '(**(NativeFunction *)(*(int *)self + 0x20))(param_2,param_3);',
            'GhidraVirtualCall2(self, 0x20,param_2,param_3);')
        for offset in (0x18, 0x1c):
            literal = f'{offset:#x}'
            body = body.replace(
                f'(**(NativeFunction *)(*(int *)self + {literal}))(param_2,param_3);',
                f'GhidraVirtualCall2(self, {offset:#x},param_2,param_3);')
        body = body.replace(
            '(*(NativeFunction )**(u32 **)self)(param_1,param_2,param_3)',
            'GhidraVirtualCall3(self, 0,param_1,param_2,param_3)')
    if address == '0041fb35':
        body = body.replace('int iVar1;', 'int iVar1;\n  GhidraTraceCString("41fb35-path",param_1);', 1)
    body = use_byte_addresses_for_global_arithmetic(body)
    body = use_byte_addresses_for_overlapping_global_fields(body)
    body = preserve_ghidra_stack_layout(body, address)
    brace = body.find('{')
    if brace < 0:
        raise ValueError(f'{address}: function body has no opening brace')
    frame_trace = ''
    if address == '00475264':
        frame_trace = (
            '\n  GhidraProbeAddress = (uintptr_t)_AddressOfReturnAddress();'
            '\n  GhidraTraceFrame(0x00475264u, "entry");'
            '\n  GhidraTraceProbe("entry");')
    elif address in {'004755b4', '004817e0', '00474bd7', '0042f699', '0041fb35'}:
        frame_trace = (f'\n  GhidraTraceFrame(0x{address}u, "entry");')
    elif address == '0047ec82':
        frame_trace = '\n  GhidraTraceProbe("47ec82-entry");'
    body = repair_nonvoid_tail_call(body, address)
    return (body[:brace + 1] + f'\n  GhidraTrace(0x{address}u);'
            + frame_trace + body[brace + 1:])


def function_name(header):
    name_text = re.sub(r'__declspec\s*\([^)]*\)', '', header)
    match = re.search(r'([A-Za-z_~][A-Za-z0-9_:~@]*)\s*\(', name_text)
    if not match:
        raise ValueError(f'cannot parse function header: {header}')
    return match.group(1)


def load_call_graph():
    graph = {}
    with CALLS.open(encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            caller = row['caller'].lower().removeprefix('0x').zfill(8)
            callee = row['callee'].lower().removeprefix('0x').zfill(8)
            if callee.startswith('external:'):
                continue
            graph.setdefault(caller, set()).add(callee)
    return graph


def replace_symbol(text, old, new):
    if re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', old):
        return re.sub(rf'(?<![A-Za-z0-9_]){re.escape(old)}(?![A-Za-z0-9_])',
                      new, text)
    return text.replace(old, new)


def generate(source, language):
    overrides = load_overrides(INFERRED_OVERRIDES)
    overrides.update(load_overrides(OVERRIDES))
    raw_records = []
    for path in sorted(source.glob('*.c')):
        header, body = split_record(path, overrides)
        raw_records.append((path.stem, header, body))

    names_by_address = {
        address: function_name(header) for address, header, _ in raw_records
    }
    addresses_by_name = {}
    for address, name in names_by_address.items():
        addresses_by_name.setdefault(name, []).append(address)
    call_graph = load_call_graph()
    unique_renames = {
        name: f'Native_{addresses[0]}'
        for name, addresses in addresses_by_name.items()
        if len(addresses) == 1 and not name.startswith('FUN_')
    }
    records = []
    for address, original_header, original_body in raw_records:
        old_name = names_by_address[address]
        candidates = addresses_by_name[old_name]
        tail = original_body[len(original_header):]
        for called_name, stable_name in unique_renames.items():
            tail = replace_symbol(tail, called_name, stable_name)
        for called_name, called_addresses in addresses_by_name.items():
            if len(called_addresses) <= 1:
                continue
            calls = sorted(set(called_addresses).intersection(
                call_graph.get(address, set())))
            if len(calls) == 1:
                tail = replace_symbol(
                    tail, called_name, f'Native_{calls[0]}')
        header = original_header
        if old_name in unique_renames or len(candidates) > 1:
            header = replace_symbol(header, old_name, f'Native_{address}')
        header, tail = recover_vsprintf_variadic(header, tail)
        body = header + tail
        records.append((address, header, convert(body, address)))

    readable_renames = {
        function_name(header): READABLE_FUNCTION_NAMES[address]
        for address, header, _ in records
        if address in READABLE_FUNCTION_NAMES
    }
    renamed_records = []
    for address, header, body in records:
        for native_name, readable_name in readable_renames.items():
            header = replace_symbol(header, native_name, readable_name)
            body = replace_symbol(body, native_name, readable_name)
        renamed_records.append((address, header, body))
    records = renamed_records

    prelude = 'native_prelude.hpp' if language == 'cxx' else 'native_prelude_c.h'
    lines = [
        '// Generated translation draft. Do not treat as verified source.',
        '#include ' + chr(34) + prelude + chr(34),
        '',
    ]
    if language == 'cxx':
        lines.append('extern ' + chr(34) + 'C' + chr(34) + ' {')
    for _, header, _ in records:
        lines.append(f'{header};')
    if language == 'cxx':
        lines.append('}')
    lines.append('')
    names = set()
    pattern = re.compile(
        r'\b(?:GHIDRA_SWITCHDATA|_?DAT|_?PTR|_?UNK|_?s)_[A-Za-z0-9_]+')
    for _, _, body in records:
        names.update(pattern.findall(body))
    global_addresses = {}
    for name in names:
        match = re.search(r'([0-9A-Fa-f]{8})$', name)
        if match and not name.startswith(('s_', '_s_', 'GHIDRA_SWITCHDATA_')):
            global_addresses[name] = int(match.group(1), 16)
    byte_addresses = byte_global_addresses()
    byte_global_names = {
        name for name, value in global_addresses.items()
        if value in byte_addresses
    } | KNOWN_BYTE_GLOBALS
    for name in sorted(names):
        match = re.search(r'([0-9A-Fa-f]{8})$', name)
        if not match:
            continue
        value = int(match.group(1), 16)
        if language == 'c':
            if name.startswith('s_') or name.startswith('_s_'):
                replacement = f'((char *)GHIDRA_IMAGE_ADDRESS(0x{value:08x}u))'
            elif name.startswith('GHIDRA_SWITCHDATA_'):
                replacement = f'((u32 *)GHIDRA_IMAGE_ADDRESS(0x{value:08x}u))'
            elif name in byte_global_names:
                replacement = f'(*((u8 *)GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
            elif name in CALLBACK_GLOBALS:
                replacement = f'(*((NativeFunction *)GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
            elif name in POINTER_GLOBALS:
                pointee = POINTER_GLOBALS[name]
                replacement = f'(*(({pointee} **)GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
            else:
                replacement = f'(*((u32 *)GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
        elif name.startswith('s_') or name.startswith('_s_'):
            replacement = f'(static_cast<char *>(GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
        elif name.startswith('GHIDRA_SWITCHDATA_'):
            replacement = f'(static_cast<u32 *>(GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
        elif name in byte_global_names:
            replacement = f'(*static_cast<u8 *>(GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
        elif name in CALLBACK_GLOBALS:
            replacement = f'(*static_cast<NativeFunction *>(GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
        elif name in POINTER_GLOBALS:
            pointee = POINTER_GLOBALS[name]
            replacement = f'(*static_cast<{pointee} **>(GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
        else:
            replacement = f'(*static_cast<u32 *>(GHIDRA_IMAGE_ADDRESS(0x{value:08x}u)))'
        lines.append(f'#define {name} {replacement}')
    lines.append('')
    for address, header, body in records:
        lines.append(f'// Native address 0x{address}: editable C++ draft.')
        lines.append(body.strip())
        lines.append('')
    return '\n'.join(lines) + '\n', records


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--source', type=Path, default=SOURCE)
    parser.add_argument('--language', choices=('c', 'cxx'), default='cxx')
    args = parser.parse_args()
    text, records = generate(args.source, args.language)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(text, encoding='utf-8', newline='\n')
    print(f'generated {len(records)} C++ drafts: {args.output}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
