#!/usr/bin/env python3
import argparse
import csv
import hashlib
import json
import subprocess
import threading
from pathlib import Path

import frida
import pefile

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_VECTORS = ROOT / 'tests' / 'vectors' / 'win32_image_wrappers.tsv'
REFERENCE_MODULES = ROOT / 'reference' / 'manifests' / 'reference-modules.json'

FRIDA_SOURCE = r'''
const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let currentVector = null;
let captured = null;

function muteNativeAudioImports() {
  const noAudio = new NativeCallback(() => 0, 'int', [], 'mscdecl');
  const noSound = new NativeCallback(
      () => 0, 'int', ['pointer', 'uint'], 'stdcall');
  const noMci = new NativeCallback(
      () => 0, 'int', ['uint', 'uint', 'uint', 'uint'], 'stdcall');
  keepAlive.push(noAudio, noSound, noMci);
  const ntHeaders = moduleBase.add(moduleBase.add(0x3c).readU32()).add(4);
  const importRva = ntHeaders.add(20).add(0x60 + 8).readU32();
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
        const importedName = moduleBase.add((thunk & 0x7FFFFFFF) + 2)
            .readUtf8String();
        replacement = importedName === 'sndPlaySoundA' ? noSound : noMci;
      }
      iat.add(index * 4).writePointer(replacement);
    }
  }
}

function asU32(value) {
  return typeof value === 'number' ? value >>> 0 : value.toUInt32();
}

function recordSetDib(a0, a1, a2, a3) {
  captured.count += 1;
  captured.arguments = [asU32(a0), asU32(a1), asU32(a2), asU32(a3),
                        0, 0, 0, 0, 0];
  return currentVector.returnValue >>> 0;
}

function recordCreateDib(a0, a1, a2, a3, a4, a5) {
  captured.count += 1;
  captured.arguments = [asU32(a0), asU32(a1), asU32(a2), asU32(a3),
                        asU32(a4), asU32(a5), 0, 0, 0];
  return ptr(currentVector.returnValue >>> 0);
}

function recordGetObject(a0, a1, a2) {
  captured.count += 1;
  captured.arguments = [asU32(a0), asU32(a1), asU32(a2),
                        0, 0, 0, 0, 0, 0];
  const output = ptr(a2);
  for (let index = 0; index < 24; index++) {
    output.add(index).writeU8((0xA0 + index) & 0xFF);
  }
  output.add(20).writeU32(currentVector.arguments[1] >>> 0);
  return currentVector.returnValue;
}

function recordBitBlt(a0, a1, a2, a3, a4, a5, a6, a7, a8) {
  captured.count += 1;
  captured.arguments = [asU32(a0), asU32(a1), asU32(a2), asU32(a3),
                        asU32(a4), asU32(a5), asU32(a6), asU32(a7),
                        asU32(a8)];
  return currentVector.returnValue;
}

function recordImageListDestroy(a0) {
  captured.count += 1;
  captured.arguments = [asU32(a0), 0, 0, 0, 0, 0, 0, 0, 0];
  return currentVector.returnValue;
}

function recordImageListGetIcon(a0, a1, a2) {
  captured.count += 1;
  captured.arguments = [asU32(a0), asU32(a1), asU32(a2),
                        0, 0, 0, 0, 0, 0];
  return ptr(currentVector.returnValue >>> 0);
}

function recordImageListDraw(a0, a1, a2, a3, a4, a5) {
  captured.count += 1;
  captured.arguments = [asU32(a0), asU32(a1), asU32(a2), asU32(a3),
                        asU32(a4), asU32(a5), 0, 0, 0];
  return currentVector.returnValue;
}

function recordImageListGetIconSize(a0, a1, a2) {
  captured.count += 1;
  captured.arguments = [asU32(a0), 0, 0, 0, 0, 0, 0, 0, 0];
  ptr(a1).writeS32(currentVector.arguments[1] | 0);
  ptr(a2).writeS32(currentVector.arguments[2] | 0);
  return currentVector.returnValue;
}

function recordDeleteObject(a0) {
  captured.count += 1;
  captured.arguments = [asU32(a0), 0, 0, 0, 0, 0, 0, 0, 0];
  return currentVector.returnValue;
}

function recordPointerCheck(a0, a1) {
  captured.count += 1;
  captured.arguments = [asU32(a0), asU32(a1), 0, 0, 0, 0, 0, 0, 0];
  return currentVector.returnValue;
}

function recordCodePointerCheck(a0) {
  captured.count += 1;
  captured.arguments = [asU32(a0), 0, 0, 0, 0, 0, 0, 0, 0];
  return currentVector.returnValue;
}

function recordCDAudio(a0) {
  captured.count += 1;
  captured.arguments = [asU32(a0), 0, 0, 0, 0, 0, 0, 0, 0];
  return currentVector.returnValue;
}

function makeThiscallWrapper(address, stackArgumentTypes = []) {
  const stackArguments = stackArgumentTypes.length;
  const trampoline = Memory.alloc(64);
  keepAlive.push(trampoline);
  const code = [0x55, 0x89, 0xE5, 0x51];
  for (let index = stackArguments; index >= 1; index--) {
    code.push(0xFF, 0x75, 8 + index * 4);
  }
  code.push(0x8B, 0x4D, 0x08, 0xE8, 0, 0, 0, 0);
  // The recovered thiscall entry points use `ret n` and therefore remove the
  // copied stack arguments themselves.
  code.push(0x59, 0xC9, 0xC3);
  Memory.patchCode(trampoline, code.length,
                   cursor => cursor.writeByteArray(code));
  const target = moduleBase.add(address - 0x400000);
  const callIndex = code.indexOf(0xE8);
  trampoline.add(callIndex + 1).writeS32(
      target.sub(trampoline.add(callIndex + 5)).toInt32());
  const argumentTypes = ['pointer'].concat(stackArgumentTypes);
  const wrapper = new NativeFunction(trampoline, 'uint32', argumentTypes);
  keepAlive.push(wrapper);
  return wrapper;
}

muteNativeAudioImports();
const setDibReplacement = new NativeCallback(
    recordSetDib, 'uint32', ['pointer', 'uint32', 'uint32', 'pointer'],
    'stdcall');
const createDibReplacement = new NativeCallback(
    recordCreateDib, 'pointer',
    ['pointer', 'pointer', 'uint32', 'pointer', 'pointer', 'uint32'],
    'stdcall');
const getObjectReplacement = new NativeCallback(
    recordGetObject, 'int32', ['pointer', 'int32', 'pointer'], 'stdcall');
const bitBltReplacement = new NativeCallback(
    recordBitBlt, 'int32',
    ['pointer', 'int32', 'int32', 'int32', 'int32', 'pointer',
     'int32', 'int32', 'uint32'], 'stdcall');
const imageListDestroyReplacement = new NativeCallback(
    recordImageListDestroy, 'int32', ['pointer'], 'stdcall');
const imageListGetIconReplacement = new NativeCallback(
    recordImageListGetIcon, 'pointer',
    ['pointer', 'int32', 'uint32'], 'stdcall');
const imageListDrawReplacement = new NativeCallback(
    recordImageListDraw, 'int32',
    ['pointer', 'int32', 'pointer', 'int32', 'int32', 'uint32'], 'stdcall');
const imageListGetIconSizeReplacement = new NativeCallback(
    recordImageListGetIconSize, 'int32',
    ['pointer', 'pointer', 'pointer'], 'stdcall');
const deleteObjectReplacement = new NativeCallback(
    recordDeleteObject, 'int32', ['pointer'], 'stdcall');
const pointerCheckReplacement = new NativeCallback(
    recordPointerCheck, 'int32', ['pointer', 'uint'], 'stdcall');
const codePointerCheckReplacement = new NativeCallback(
    recordCodePointerCheck, 'int32', ['pointer'], 'stdcall');
const cdAudioPauseReplacement = new NativeCallback(
    recordCDAudio, 'uint32', ['pointer']);
const cdAudioResumeReplacement = new NativeCallback(
    recordCDAudio, 'uint32', ['pointer']);
const cdAudioIsPlayingReplacement = new NativeCallback(
    recordCDAudio, 'uint32', ['pointer']);
const cdAudioNumTracksReplacement = new NativeCallback(
    recordCDAudio, 'uint32', ['pointer']);
keepAlive.push(setDibReplacement, createDibReplacement, getObjectReplacement,
               bitBltReplacement, imageListDestroyReplacement,
               imageListGetIconReplacement, imageListDrawReplacement,
               imageListGetIconSizeReplacement, deleteObjectReplacement,
               pointerCheckReplacement,
               codePointerCheckReplacement, cdAudioPauseReplacement,
               cdAudioResumeReplacement, cdAudioIsPlayingReplacement,
               cdAudioNumTracksReplacement);
const setDibIat = moduleBase.add(__SET_DIB_IAT_RVA__);
const createDibIat = moduleBase.add(__CREATE_DIB_IAT_RVA__);
const getObjectIat = moduleBase.add(__GET_OBJECT_IAT_RVA__);
const bitBltIat = moduleBase.add(__BITBLT_IAT_RVA__);
const imageListDestroyIat = moduleBase.add(__IMAGE_LIST_DESTROY_IAT_RVA__);
const imageListGetIconIat = moduleBase.add(__IMAGE_LIST_GET_ICON_IAT_RVA__);
const imageListDrawIat = moduleBase.add(__IMAGE_LIST_DRAW_IAT_RVA__);
const imageListGetIconSizeIat =
    moduleBase.add(__IMAGE_LIST_GET_ICON_SIZE_IAT_RVA__);
const deleteObjectIat = moduleBase.add(__DELETE_OBJECT_IAT_RVA__);
const badReadIat = moduleBase.add(__IS_BAD_READ_PTR_IAT_RVA__);
const badWriteIat = moduleBase.add(__IS_BAD_WRITE_PTR_IAT_RVA__);
const badCodeIat = moduleBase.add(__IS_BAD_CODE_PTR_IAT_RVA__);
const cdAudioPauseIat = moduleBase.add(__CD_AUDIO_PAUSE_IAT_RVA__);
const cdAudioResumeIat = moduleBase.add(__CD_AUDIO_RESUME_IAT_RVA__);
const cdAudioIsPlayingIat = moduleBase.add(__CD_AUDIO_IS_PLAYING_IAT_RVA__);
const cdAudioNumTracksIat = moduleBase.add(__CD_AUDIO_NUM_TRACKS_IAT_RVA__);
Memory.protect(setDibIat, Process.pointerSize, 'rw-');
Memory.protect(createDibIat, Process.pointerSize, 'rw-');
Memory.protect(getObjectIat, Process.pointerSize, 'rw-');
Memory.protect(bitBltIat, Process.pointerSize, 'rw-');
Memory.protect(imageListDestroyIat, Process.pointerSize, 'rw-');
Memory.protect(imageListGetIconIat, Process.pointerSize, 'rw-');
Memory.protect(imageListDrawIat, Process.pointerSize, 'rw-');
Memory.protect(imageListGetIconSizeIat, Process.pointerSize, 'rw-');
Memory.protect(deleteObjectIat, Process.pointerSize, 'rw-');
Memory.protect(badReadIat, Process.pointerSize, 'rw-');
Memory.protect(badWriteIat, Process.pointerSize, 'rw-');
Memory.protect(badCodeIat, Process.pointerSize, 'rw-');
Memory.protect(cdAudioPauseIat, Process.pointerSize, 'rw-');
Memory.protect(cdAudioResumeIat, Process.pointerSize, 'rw-');
Memory.protect(cdAudioIsPlayingIat, Process.pointerSize, 'rw-');
Memory.protect(cdAudioNumTracksIat, Process.pointerSize, 'rw-');
setDibIat.writePointer(setDibReplacement);
createDibIat.writePointer(createDibReplacement);
getObjectIat.writePointer(getObjectReplacement);
bitBltIat.writePointer(bitBltReplacement);
imageListDestroyIat.writePointer(imageListDestroyReplacement);
imageListGetIconIat.writePointer(imageListGetIconReplacement);
imageListDrawIat.writePointer(imageListDrawReplacement);
imageListGetIconSizeIat.writePointer(imageListGetIconSizeReplacement);
deleteObjectIat.writePointer(deleteObjectReplacement);
badReadIat.writePointer(pointerCheckReplacement);
badWriteIat.writePointer(pointerCheckReplacement);
badCodeIat.writePointer(codePointerCheckReplacement);
cdAudioPauseIat.writePointer(cdAudioPauseReplacement);
cdAudioResumeIat.writePointer(cdAudioResumeReplacement);
cdAudioIsPlayingIat.writePointer(cdAudioIsPlayingReplacement);
cdAudioNumTracksIat.writePointer(cdAudioNumTracksReplacement);

const setDib = new NativeFunction(
    moduleBase.add(0x47F402 - 0x400000), 'uint32',
    ['pointer', 'uint32', 'uint32', 'pointer'], 'stdcall');
const createDib = new NativeFunction(
    moduleBase.add(0x47F3CC - 0x400000), 'pointer',
    ['pointer', 'pointer', 'pointer'], 'stdcall');
const getObjectBits = new NativeFunction(
    moduleBase.add(0x47F3E6 - 0x400000), 'pointer',
    ['pointer', 'pointer'], 'stdcall');
const bitBlt = new NativeFunction(
    moduleBase.add(0x47F41B - 0x400000), 'int32',
    ['pointer', 'int32', 'int32', 'int32', 'int32', 'pointer',
     'int32', 'int32'], 'stdcall');
const destroyImageList = makeThiscallWrapper(0x40B17F);
const imageListGetIconFor = makeThiscallWrapper(
    0x40B38B, ['uint32', 'uint32']);
const deletePaletteObject = makeThiscallWrapper(0x40B518);
const imageListDraw = makeThiscallWrapper(
    0x40B75F, ['pointer', 'int32', 'int32']);
const imageListWidth = makeThiscallWrapper(0x40B78D);
const imageListHeight = makeThiscallWrapper(0x40B7BC);
const imageListSize = makeThiscallWrapper(
    0x40B7EB, ['pointer', 'pointer']);
const imageListIcon = makeThiscallWrapper(0x40B80C);
const deletePaletteWrapper = makeThiscallWrapper(0x40B8E0);
const isReadable = new NativeFunction(
    moduleBase.add(0x483E20 - 0x400000), 'int32',
    ['pointer', 'uint']);
const isWritable = new NativeFunction(
    moduleBase.add(0x483E40 - 0x400000), 'int32',
    ['pointer', 'uint']);
const isExecutable = new NativeFunction(
    moduleBase.add(0x483E60 - 0x400000), 'int32',
    ['pointer']);
const cdAudioPause = makeThiscallWrapper(0x4744FB);
const cdAudioResume = makeThiscallWrapper(0x474516);
const cdAudioIsPlaying = makeThiscallWrapper(0x474531);
const cdAudioNumTracks = makeThiscallWrapper(0x474596);
keepAlive.push(setDib, createDib, getObjectBits, bitBlt, destroyImageList,
               imageListGetIconFor, deletePaletteObject, imageListDraw,
               imageListWidth, imageListHeight, imageListSize, imageListIcon,
               deletePaletteWrapper, isReadable, isWritable, isExecutable,
               cdAudioPause, cdAudioResume, cdAudioIsPlaying,
               cdAudioNumTracks);

function hex8(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function snapshot(vector) {
  currentVector = vector;
  captured = {count: 0, arguments: [0, 0, 0, 0, 0, 0, 0, 0, 0]};
  const args = vector.arguments;
  let result = 0;
  let compared = 0;
  if (vector.function === 0x0047F402) {
    compared = 4;
    result = setDib(ptr(args[0]), args[1], args[2], ptr(args[3]));
  } else if (vector.function === 0x0047F3CC) {
    compared = 6;
    result = asU32(createDib(ptr(args[0]), ptr(args[1]), ptr(args[3])));
  } else if (vector.function === 0x0047F3E6) {
    compared = 2;
    const output = Memory.alloc(24);
    result = asU32(getObjectBits(ptr(args[0]), output));
  } else if (vector.function === 0x0047F41B) {
    compared = 9;
    result = asU32(bitBlt(
        ptr(args[0]), args[1], args[2], args[3], args[4], ptr(args[5]),
        args[6], args[7]));
  } else if (vector.function === 0x0040B17F ||
             vector.function === 0x0040B80C) {
    const holder = Memory.alloc(8);
    holder.writePointer(ptr(args[0]));
    holder.add(4).writeU32(args[1]);
    if (vector.function === 0x0040B17F) {
      compared = 1;
      result = asU32(destroyImageList(holder));
      if (captured.count === 0) result = 0xFFFFFFFF;
    } else {
      compared = 3;
      result = asU32(imageListIcon(holder));
    }
  } else if (vector.function === 0x0040B38B) {
    const holder = Memory.alloc(4);
    holder.writePointer(ptr(args[0]));
    compared = 3;
    imageListGetIconFor(holder, args[1], args[2]);
    result = 0;
  } else if (vector.function === 0x0040B75F) {
    const holder = Memory.alloc(8);
    holder.writePointer(ptr(args[0]));
    holder.add(4).writeU32(args[1]);
    compared = 6;
    imageListDraw(holder, ptr(args[2]), asU32(args[3]), asU32(args[4]));
    result = 0;
  } else if (vector.function === 0x0040B78D ||
             vector.function === 0x0040B7BC) {
    const holder = Memory.alloc(4);
    holder.writePointer(ptr(args[0]));
    compared = 1;
    result = vector.function === 0x0040B78D
        ? asU32(imageListWidth(holder)) : asU32(imageListHeight(holder));
  } else if (vector.function === 0x0040B7EB) {
    const holder = Memory.alloc(4);
    holder.writePointer(ptr(args[0]));
    const width = Memory.alloc(4);
    const height = Memory.alloc(4);
    width.writeS32(args[1] | 0);
    height.writeS32(args[2] | 0);
    compared = 3;
    imageListSize(holder, width, height);
    captured.arguments[1] = width.readU32();
    captured.arguments[2] = height.readU32();
    result = 0;
  } else if (vector.function === 0x0040B518 ||
             vector.function === 0x0040B8E0) {
    const holder = Memory.alloc(4);
    holder.writePointer(ptr(args[0]));
    compared = 2;
    if (vector.function === 0x0040B518) {
      deletePaletteObject(holder);
    } else {
      deletePaletteWrapper(holder);
    }
    captured.arguments[1] = holder.readU32();
    result = 0;
  } else if (vector.function === 0x00483E20) {
    compared = 2;
    result = asU32(isReadable(ptr(args[0]), args[1]));
  } else if (vector.function === 0x00483E40) {
    compared = 2;
    result = asU32(isWritable(ptr(args[0]), args[1]));
  } else if (vector.function === 0x00483E60) {
    compared = 1;
    result = asU32(isExecutable(ptr(args[0])));
  } else if (vector.function === 0x004744FB ||
             vector.function === 0x00474516 ||
             vector.function === 0x00474531 ||
             vector.function === 0x00474596) {
    const holder = Memory.alloc(8);
    holder.writePointer(ptr(0));
    holder.add(4).writePointer(ptr(args[1]));
    compared = 1;
    if (vector.function === 0x004744FB) {
      result = asU32(cdAudioPause(holder));
    } else if (vector.function === 0x00474516) {
      result = asU32(cdAudioResume(holder));
    } else if (vector.function === 0x00474531) {
      result = asU32(cdAudioIsPlaying(holder));
    } else {
      result = asU32(cdAudioNumTracks(holder));
    }
  } else {
    throw new Error('unknown vector function: ' + vector.name);
  }
  const expected = args.slice();
  if (vector.function === 0x0047F3E6) expected[1] = 0x18;
  if (vector.function === 0x0047F41B) expected[8] = 0x00CC0020;
  if (vector.function === 0x0040B80C) expected[2] = 0;
  if (vector.function === 0x0040B75F) expected[5] = 0;
  if (vector.function === 0x0040B518 || vector.function === 0x0040B8E0) {
    expected[1] = 0;
  }
  if (vector.function === 0x004744FB || vector.function === 0x00474516 ||
      vector.function === 0x00474531 || vector.function === 0x00474596) {
    expected[0] = args[1];
  }
  let matches = 0;
  for (let index = 0; index < compared; index++) {
    if (captured.arguments[index] === expected[index]) matches |= 1 << index;
  }
  return `name=${vector.name} calls=${captured.count} args=` +
      captured.arguments.slice(0, compared).map(hex8).join(',') +
      ` matches=${hex8(matches)} result=${hex8(result)}`;
}

Interceptor.attach(moduleBase.add(0x483BC0 - 0x400000), {
  onLeave() {
    try {
      send({rows: vectors.map(snapshot), done: true});
    } catch (error) {
      send({error: String(error && error.stack || error)});
    }
    this.context.eip = this.returnAddress;
    this.context.esp = this.context.esp.add(4);
  }
});
'''


def load_vectors(path):
    rows = []
    with path.open(newline='', encoding='utf-8') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            rows.append({
                'name': row['case'],
                'function': int(row['function'], 16),
                'arguments': [int(row[f'a{index}'], 16) for index in range(8)],
                'returnValue': int(row['return_value'], 16),
            })
    if not rows:
        raise ValueError('differential vector file is empty')
    return rows


def load_reference_digest():
    modules = json.loads(REFERENCE_MODULES.read_text(encoding='utf-8'))
    for module in modules['modules']:
        if module['file'] == 'Ekd5.exe':
            return module['sha256']
    raise RuntimeError('Ekd5.exe is absent from the reference manifest')


def find_import_iat(executable, imported_name):
    image = pefile.PE(str(executable), fast_load=True)
    image.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT']])
    for module in image.DIRECTORY_ENTRY_IMPORT:
        for imported in module.imports:
            if imported.name == imported_name.encode('ascii'):
                return imported.address - image.OPTIONAL_HEADER.ImageBase
    raise RuntimeError(imported_name + ' import is absent')


def run_native(vectors, executable, cwd):
    finished = threading.Event()
    payloads = []
    errors = []

    def on_message(message, _data):
        if message.get('type') == 'error':
            errors.append(message.get('description', 'native worker failed'))
            finished.set()
            return
        if message.get('type') != 'send':
            return
        payload = message.get('payload', {})
        if 'error' in payload:
            errors.append(payload['error'])
            finished.set()
        elif payload.get('done'):
            payloads.append(payload)
            finished.set()

    source = (FRIDA_SOURCE
              .replace('__VECTORS__', json.dumps(vectors, separators=(',', ':')))
              .replace('__SET_DIB_IAT_RVA__',
                       hex(find_import_iat(executable, 'SetDIBColorTable')))
              .replace('__CREATE_DIB_IAT_RVA__',
                       hex(find_import_iat(executable, 'CreateDIBSection')))
              .replace('__GET_OBJECT_IAT_RVA__',
                       hex(find_import_iat(executable, 'GetObjectA')))
              .replace('__BITBLT_IAT_RVA__',
                       hex(find_import_iat(executable, 'BitBlt')))
              .replace('__IMAGE_LIST_DESTROY_IAT_RVA__',
                       hex(find_import_iat(executable, 'ImageList_Destroy')))
              .replace('__IMAGE_LIST_GET_ICON_IAT_RVA__',
                       hex(find_import_iat(executable, 'ImageList_GetIcon')))
               .replace('__IMAGE_LIST_DRAW_IAT_RVA__',
                       hex(find_import_iat(executable, 'ImageList_Draw')))
               .replace('__IMAGE_LIST_GET_ICON_SIZE_IAT_RVA__',
                       hex(find_import_iat(executable,
                                           'ImageList_GetIconSize')))
               .replace('__DELETE_OBJECT_IAT_RVA__',
                       hex(find_import_iat(executable, 'DeleteObject')))
              .replace('__IS_BAD_READ_PTR_IAT_RVA__',
                       hex(find_import_iat(executable, 'IsBadReadPtr')))
              .replace('__IS_BAD_WRITE_PTR_IAT_RVA__',
                       hex(find_import_iat(executable, 'IsBadWritePtr')))
              .replace('__IS_BAD_CODE_PTR_IAT_RVA__',
                       hex(find_import_iat(executable, 'IsBadCodePtr')))
              .replace('__CD_AUDIO_PAUSE_IAT_RVA__',
                       hex(find_import_iat(executable, 'CDAudioPause')))
              .replace('__CD_AUDIO_RESUME_IAT_RVA__',
                       hex(find_import_iat(executable, 'CDAudioResume')))
              .replace('__CD_AUDIO_IS_PLAYING_IAT_RVA__',
                       hex(find_import_iat(executable, 'CDAudioIsPlaying')))
              .replace('__CD_AUDIO_NUM_TRACKS_IAT_RVA__',
                       hex(find_import_iat(executable,
                                           'CDAudioGetNumTracks'))))
    device = frida.get_local_device()
    pid = device.spawn([str(executable)], cwd=str(cwd), stdio='pipe')
    session = None
    try:
        session = device.attach(pid)
        script = session.create_script(source)
        script.on('message', on_message)
        script.load()
        device.resume(pid)
        if not finished.wait(30):
            raise RuntimeError('image-wrapper worker produced no snapshot')
        if errors:
            raise RuntimeError(errors[0])
        return payloads[0]['rows']
    finally:
        if session is not None:
            session.detach()
        try:
            device.kill(pid)
        except frida.ProcessNotFoundError:
            pass


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--working-directory', type=Path)
    parser.add_argument('--cxx-probe', type=Path, required=True)
    parser.add_argument('--vectors', type=Path, default=DEFAULT_VECTORS)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()

    executable = args.exe.resolve()
    cwd = (args.working_directory or executable.parent).resolve()
    probe = args.cxx_probe.resolve()
    vectors = load_vectors(args.vectors.resolve())
    digest = hashlib.sha256(executable.read_bytes()).hexdigest()
    if digest != load_reference_digest():
        raise ValueError('Ekd5.exe digest does not match the reference manifest')

    native_rows = run_native(vectors, executable, cwd)
    completed = subprocess.run(
        [str(probe), str(args.vectors.resolve())], check=True,
        capture_output=True, text=True, encoding='utf-8')
    cxx_rows = completed.stdout.splitlines()
    if cxx_rows != native_rows:
        for index, (expected, actual) in enumerate(zip(cxx_rows, native_rows)):
            if expected != actual:
                print(f'mismatch at row {index}: C++={expected!r} native={actual!r}')
                break
        if len(cxx_rows) != len(native_rows):
            print(f'row count mismatch: C++={len(cxx_rows)} native={len(native_rows)}')
        return 1

    output_digest = hashlib.sha256(
        ('\n'.join(cxx_rows) + '\n').encode('utf-8')).hexdigest()
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(json.dumps({
            'schemaVersion': 1,
            'suite': 'win32-image-wrappers',
            'nativeImage': 'Ekd5.exe',
            'nativeImageSha256': digest,
            'cxxProbeSha256': hashlib.sha256(probe.read_bytes()).hexdigest(),
            'vectorCount': len(vectors),
            'outputSha256': output_digest,
            'functions': [
                '0x0047F402', '0x0047F3CC', '0x0047F3E6', '0x0047F41B',
                '0x0040B17F', '0x0040B38B', '0x0040B518', '0x0040B75F',
                '0x0040B78D', '0x0040B7BC', '0x0040B7EB', '0x0040B80C',
                '0x0040B8E0', '0x00483E20', '0x00483E40', '0x00483E60',
                '0x004744FB', '0x00474516', '0x00474531', '0x00474596',
            ],
        }, indent=2) + '\n', encoding='utf-8')
    print(f'PASS: {len(vectors)} image-wrapper snapshots match')
    print('output sha256: ' + output_digest)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
