
#!/usr/bin/env python3
import argparse
import csv
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NATIVE_LEDGER = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
TRANSLATION_LEDGER = ROOT / 'reference' / 'manifests' / 'translation-ledger.tsv'
DLL_TRANSLATION_LEDGER = (
    ROOT / 'reference' / 'manifests' / 'dll-translation-ledger.tsv')
VALID_STATES = {
    'untranslated',
    'cxx-draft',
    'translated-pending-native-differential',
    'differential-verified',
    'blocked',
}


def load_native_functions():
    data = json.loads(NATIVE_LEDGER.read_text(encoding='utf-8'))
    result = {'main': data['mainModule']['functions']}
    for module in data.get('dllModules', []):
        result[module['module']] = module['functions']
    return result


def load_translations(errors):
    result = {}
    with TRANSLATION_LEDGER.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter=chr(9)):
            address = row['address'].upper()
            state = row['state']
            source = row['source']
            if address in result:
                errors.append(f'duplicate translation address: {address}')
            if state not in VALID_STATES:
                errors.append(f'invalid state for {address}: {state}')
            if not (ROOT / source).is_file():
                errors.append(f'missing source for {address}: {source}')
            result[address] = row
    return result


def load_dll_translations(errors):
    result = {}
    with DLL_TRANSLATION_LEDGER.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter=chr(9)):
            key = (row['module'], row['address'].upper())
            state = row['state']
            source = row['source']
            if key in result:
                errors.append(f'duplicate DLL translation address: {key}')
            if state not in VALID_STATES:
                errors.append(f'invalid state for {key}: {state}')
            if not (ROOT / source).is_file():
                errors.append(f'missing source for {key}: {source}')
            result[key] = row
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    parser.add_argument(
        '--list-addresses',
        action='store_true',
        help='include the native address inventory after the readable summary',
    )
    args = parser.parse_args()

    errors = []
    native_modules = load_native_functions()
    translations = load_translations(errors)
    dll_translations = load_dll_translations(errors)
    main_addresses = {
        function['address'].upper()
        for function in native_modules['main']
    }
    for address in translations:
        if address not in main_addresses:
            errors.append(f'unknown main-image address: {address}')
    for module, address in dll_translations:
        if module not in native_modules or module == 'main':
            errors.append(f'unknown DLL module: {module}')
            continue
        if address not in {
                function['address'].upper()
                for function in native_modules[module]}:
            errors.append(f'unknown {module} address: {address}')

    state_counts = {state: 0 for state in VALID_STATES}
    state_counts['resource-or-crt'] = 0
    module_counts = {}
    native_count = 0
    for module, functions in native_modules.items():
        counts = {state: 0 for state in VALID_STATES}
        counts['resource-or-crt'] = 0
        for function in functions:
            native_count += 1
            address = function['address'].upper()
            state = function.get('desktopState', 'untranslated')
            if module == 'main' and address in translations:
                state = translations[address]['state']
            elif (module, address) in dll_translations:
                state = dll_translations[(module, address)]['state']
            if state not in counts:
                state = 'untranslated'
            counts[state] += 1
            state_counts[state] += 1
        module_counts[module] = counts

    excluded = state_counts['resource-or-crt']
    translatable = native_count - excluded
    print('native inventory entries:', native_count)
    print('resource-or-crt excluded:', excluded)
    print('translatable functions:', translatable)
    for state in sorted(state_counts):
        if state == 'resource-or-crt':
            continue
        print('%s: %d' % (state, state_counts[state]))
    print('module breakdown:')
    for module, counts in module_counts.items():
        verified = counts['differential-verified']
        translated = (verified + counts['cxx-draft'] +
                      counts['translated-pending-native-differential'])
        remaining = (counts['untranslated'] + counts['cxx-draft'] +
                     counts['translated-pending-native-differential'] +
                     counts['blocked'])
        print('%s: total=%d verified=%d translated=%d remaining=%d excluded=%d' %
              (module, sum(counts.values()), verified, translated,
               remaining, counts['resource-or-crt']))
    if args.list_addresses:
        for address, row in sorted(translations.items()):
            print(address, row['state'], row['source'])
        for (module, address), row in sorted(dll_translations.items()):
            print(f'{module}::{address}', row['state'], row['source'])

    if errors:
        for error in errors:
            print('ERROR:', error)
        return 1
    if args.check:
        print('PASS: translation inventory is consistent')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
