#!/usr/bin/env python3
'''Extract a relocated-ready native PE image and its structural manifest.'''
import argparse
import json
from pathlib import Path

from native_pe import PEImage, hash_bytes


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_PE = ROOT.parent / 'sanguozhi' / 'Ekd5.exe'


def build(pe_path):
    pe = PEImage(pe_path.read_bytes(), pe_path)
    image = pe.mapped_image()
    relocations = pe.relocations()
    imports = pe.imports()
    valid_relocations = []
    for relocation in relocations:
        if relocation.kind != 3:
            continue
        if relocation.rva + 4 > len(image):
            raise ValueError(f'relocation exceeds image: 0x{relocation.rva:x}')
        target = int.from_bytes(image[relocation.rva:relocation.rva + 4], 'little')
        if target:
            valid_relocations.append({
                'rva': relocation.rva,
                'targetVa': target,
            })
    return image, {
        'schemaVersion': 1,
        'kind': 'i386-pe-mapped-image',
        'source': {
            'file': pe_path.name,
            'sha256': pe.sha256,
            'bytes': len(pe.data),
        },
        'image': {
            'sha256': hash_bytes(image),
            'bytes': len(image),
            'preferredBase': pe.image_base,
            'entryPointRva': pe.entry_point,
            'entryPointVa': pe.image_base + pe.entry_point,
            'sectionAlignment': pe.section_alignment,
            'fileAlignment': pe.file_alignment,
            'headerBytes': pe.size_of_headers,
            'fixedImage': not bool(pe.relocation_rva_size[0]),
        },
        'sections': [
            {
                'name': section.name,
                'va': pe.image_base + section.virtual_address,
                'rva': section.virtual_address,
                'virtualSize': section.virtual_size,
                'rawOffset': section.raw_offset,
                'rawSize': section.raw_size,
                'characteristics': section.characteristics,
            }
            for section in pe.sections
        ],
        'relocations': {
            'count': len(relocations),
            'highLowCount': len(valid_relocations),
            'highLow': valid_relocations,
        },
        'imports': imports,
    }


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--pe', type=Path, default=DEFAULT_PE)
    parser.add_argument('--image-output', type=Path, required=True)
    parser.add_argument('--manifest-output', type=Path, required=True)
    args = parser.parse_args()
    image, manifest = build(args.pe)
    args.image_output.parent.mkdir(parents=True, exist_ok=True)
    args.manifest_output.parent.mkdir(parents=True, exist_ok=True)
    args.image_output.write_bytes(image)
    args.manifest_output.write_text(
        json.dumps(manifest, indent=2, sort_keys=True) + '\n', encoding='utf-8')
    pointer_count = manifest['relocations']['highLowCount']
    print('extracted {} bytes with {} absolute pointers: {}'.format(
        len(image), pointer_count, args.image_output))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
