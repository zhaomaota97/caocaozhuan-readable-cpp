#!/usr/bin/env python3
'''Strict, dependency-free reader for the 32-bit Ekd5 PE image.'''
from dataclasses import dataclass
import hashlib
from pathlib import Path
import struct


class PEError(ValueError):
    pass


def _u16(data, offset):
    if offset < 0 or offset + 2 > len(data):
        raise PEError(f'unreadable uint16 at file offset 0x{offset:x}')
    return struct.unpack_from('<H', data, offset)[0]


def _u32(data, offset):
    if offset < 0 or offset + 4 > len(data):
        raise PEError(f'unreadable uint32 at file offset 0x{offset:x}')
    return struct.unpack_from('<I', data, offset)[0]


@dataclass(frozen=True)
class Section:
    name: str
    virtual_address: int
    virtual_size: int
    raw_offset: int
    raw_size: int
    characteristics: int

    @property
    def mapped_size(self):
        return max(self.virtual_size, self.raw_size)


@dataclass(frozen=True)
class Relocation:
    page_rva: int
    offset: int
    kind: int

    @property
    def rva(self):
        return self.page_rva + self.offset


class PEImage:
    def __init__(self, data, path=None):
        self.data = bytes(data)
        self.path = Path(path) if path else None
        if self.data[:2] != b'MZ':
            raise PEError('missing DOS signature')
        pe_offset = _u32(self.data, 0x3c)
        if self.data[pe_offset:pe_offset + 4] != b'PE\0\0':
            raise PEError('missing PE signature')
        coff = pe_offset + 4
        self.machine = _u16(self.data, coff)
        self.number_of_sections = _u16(self.data, coff + 2)
        self.size_of_optional_header = _u16(self.data, coff + 16)
        if self.machine != 0x14c:
            raise PEError(f'expected i386 machine, found 0x{self.machine:04x}')
        optional = coff + 20
        if _u16(self.data, optional) != 0x10b:
            raise PEError('expected PE32 optional header')
        self.entry_point = _u32(self.data, optional + 16)
        self.image_base = _u32(self.data, optional + 28)
        self.section_alignment = _u32(self.data, optional + 32)
        self.file_alignment = _u32(self.data, optional + 36)
        self.size_of_image = _u32(self.data, optional + 56)
        self.size_of_headers = _u32(self.data, optional + 60)
        self.number_of_data_directories = _u32(self.data, optional + 92)
        directory_offset = optional + 96
        directories = []
        for index in range(self.number_of_data_directories):
            offset = directory_offset + index * 8
            directories.append((_u32(self.data, offset), _u32(self.data, offset + 4)))
        self.data_directories = tuple(directories)
        if self.size_of_headers > self.size_of_image or self.size_of_headers > len(self.data):
            raise PEError('invalid header size')
        sections_start = optional + self.size_of_optional_header
        self.sections = []
        for index in range(self.number_of_sections):
            offset = sections_start + index * 40
            raw_name = self.data[offset:offset + 8].rstrip(b'\0')
            raw_size = _u32(self.data, offset + 16)
            raw_offset = _u32(self.data, offset + 20)
            if raw_size and raw_offset + raw_size > len(self.data):
                raise PEError(f'section {raw_name!r} exceeds file')
            self.sections.append(Section(
                raw_name.decode('ascii', 'replace'),
                _u32(self.data, offset + 12),
                _u32(self.data, offset + 8),
                raw_offset,
                raw_size,
                _u32(self.data, offset + 36),
            ))
        self._validate_sections()

    def _validate_sections(self):
        previous_end = self.size_of_headers
        for section in sorted(self.sections, key=lambda item: item.virtual_address):
            if section.virtual_address < previous_end:
                raise PEError(f'overlapping section {section.name}')
            if section.virtual_address + section.mapped_size > self.size_of_image:
                raise PEError(f'section {section.name} exceeds image')
            previous_end = section.virtual_address + section.mapped_size

    @property
    def sha256(self):
        return hashlib.sha256(self.data).hexdigest()

    @property
    def relocation_rva_size(self):
        if len(self.data_directories) <= 5:
            return (0, 0)
        return self.data_directories[5]

    def mapped_image(self):
        image = bytearray(self.size_of_image)
        image[:self.size_of_headers] = self.data[:self.size_of_headers]
        for section in self.sections:
            if not section.raw_size:
                continue
            source_end = section.raw_offset + min(section.raw_size, section.virtual_size)
            chunk = self.data[section.raw_offset:source_end]
            image[section.virtual_address:section.virtual_address + len(chunk)] = chunk
        return image

    def relocations(self):
        rva, size = self.relocation_rva_size
        if not rva or not size:
            return []
        image = self.mapped_image()
        end = rva + size
        if end > len(image):
            raise PEError('relocation directory exceeds image')
        result = []
        cursor = rva
        while cursor < end:
            page = _u32(image, cursor)
            block_size = _u32(image, cursor + 4)
            if block_size < 8 or cursor + block_size > end:
                raise PEError('invalid relocation block')
            for entry_offset in range(cursor + 8, cursor + block_size, 2):
                entry = _u16(image, entry_offset)
                if entry == 0:
                    continue
                kind = entry >> 12
                result.append(Relocation(page, entry & 0xfff, kind))
            cursor += block_size
        return result

    def _mapped_cstring(self, image, rva):
        if rva < 0 or rva >= len(image):
            raise PEError(f'string RVA exceeds image: 0x{rva:x}')
        end = image.find(b'\0', rva)
        if end < 0:
            raise PEError(f'unterminated string at RVA 0x{rva:x}')
        return image[rva:end].decode('ascii', 'replace')

    def imports(self):
        if len(self.data_directories) <= 1 or not self.data_directories[1][0]:
            return []
        rva, size = self.data_directories[1]
        image = self.mapped_image()
        end = rva + size
        if end > len(image):
            raise PEError('import directory exceeds image')
        result = []
        cursor = rva
        while cursor + 20 <= end:
            original_thunk, timestamp, chain, name_rva, first_thunk = struct.unpack_from(
                '<IIIII', image, cursor)
            if original_thunk == timestamp == chain == name_rva == first_thunk == 0:
                break
            dll = self._mapped_cstring(image, name_rva)
            thunk_rva = original_thunk or first_thunk
            symbols = []
            while thunk_rva + 4 <= len(image):
                thunk = _u32(image, thunk_rva)
                if thunk == 0:
                    break
                if thunk & 0x80000000:
                    symbols.append({'ordinal': thunk & 0xffff})
                else:
                    symbols.append({'name': self._mapped_cstring(image, thunk + 2)})
                thunk_rva += 4
            result.append({
                'dll': dll,
                'originalFirstThunkRva': original_thunk,
                'firstThunkRva': first_thunk,
                'symbols': symbols,
            })
            cursor += 20
        return result

    def section_for_rva(self, rva):
        for section in self.sections:
            if section.virtual_address <= rva < section.virtual_address + section.mapped_size:
                return section
        return None


def hash_bytes(data):
    return hashlib.sha256(data).hexdigest()
