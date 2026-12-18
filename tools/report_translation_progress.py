
#!/usr/bin/env python3
import argparse
import csv
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NATIVE_LEDGER = ROOT / 'reference' / 'manifests' / 'function-ledger.json'
TRANSLATION_LEDGER = ROOT / 'translations' / 'ledger.tsv'
VALID_STATES = {
    'untranslated',
    'cxx-draft',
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


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()

    errors = []
    native_modules = load_native_functions()
    translations = load_translations(errors)
    native_addresses = {
        function['address'].upper()
        for functions in native_modules.values()
        for function in functions
    }
    for address in translations:
        if address not in native_addresses:
            errors.append(f'unknown native address: {address}')

    state_counts = {state: 0 for state in VALID_STATES}
    state_counts['untranslated'] = len(native_addresses) - len(translations)
    for row in translations.values():
        state_counts[row['state']] += 1

    print('native functions:', len(native_addresses))
    for state in sorted(state_counts):
        print('%s: %d' % (state, state_counts[state]))
    for address, row in sorted(translations.items()):
        print(address, row['state'], row['source'])

    if errors:
        for error in errors:
            print('ERROR:', error)
        return 1
    if args.check:
        print('PASS: translation inventory is consistent')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
