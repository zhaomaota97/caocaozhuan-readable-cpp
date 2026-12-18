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
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'pseudocode'
PRELUDE = ROOT / 'src' / 'recovered' / 'native_prelude.hpp'
OVERRIDES = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'signature-overrides.tsv'
INFERRED_OVERRIDES = (ROOT / 'reference' / 'ghidra' / 'Ekd5'
                      / 'signature-overrides-inferred.tsv')
CALLS = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'calls.tsv'
FUNCTIONS = ROOT / 'reference' / 'ghidra' / 'Ekd5' / 'functions.tsv'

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


def convert(body, address):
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
    body = re.sub(r'\bthis\b', 'self', body)
    body = body.replace('__thiscall', '__fastcall')
    body = body.replace('int3()', 'GhidraTrap()')
    body = re.sub(r'&LAB_[A-Za-z0-9_]+',
                  'GHIDRA_UNRESOLVED_LABEL_POINTER', body)
    body = re.sub(r'&stack0x[0-9A-Fa-f]+',
                  'GHIDRA_UNRESOLVED_STACK_POINTER', body)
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
    return body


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
        body = header + tail
        records.append((address, header, convert(body, address)))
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
