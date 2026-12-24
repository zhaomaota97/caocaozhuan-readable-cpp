'use strict';

const dllPath = __DLL_PATH__;
const vectors = __VECTORS__;
const module = Module.load(dllPath);
const base = module.base;
const keepAlive = [];
let current = null;
let events = '';
let returns = '';
let findIndex = 0;

function hex32(value) {
  return (value >>> 0).toString(16).padStart(8, '0');
}

function addReturn(value) {
  if (returns.length) returns += ',';
  returns += hex32(value);
}

function addEvent(value) {
  events += value + ';';
}

function cString(pointer) {
  if (pointer.isNull()) return '';
  return pointer.readUtf8String() || '';
}

const getStartupInformation = new NativeCallback(information => {
  addEvent('startup-information');
  information.add(0x2c).writeU32(current.startupFlags >>> 0);
  information.add(0x30).writeU16(current.startupShowWindow & 0xffff);
}, 'void', ['pointer'], 'stdcall');

const createProcess = new NativeCallback((
    applicationName, commandLine, processAttributes, threadAttributes,
    inheritHandles, creationFlags, environment, currentDirectory,
    information, processInformation) => {
  addEvent('create-process:application=' + cString(applicationName) +
      ':command=' + cString(commandLine) +
      ':inherit=' + hex32(inheritHandles) +
      ':flags=' + hex32(creationFlags) +
      ':environment=' + hex32(environment.toUInt32()) +
      ':directory=' + cString(currentDirectory) +
      ':show=' + hex32(information.add(0x30).readU16()));
  if ((current.createProcessResult >>> 0) === 0) return 0;
  processInformation.writePointer(ptr(0x55550010));
  processInformation.add(Process.pointerSize).writePointer(ptr(0x55550014));
  return 1;
}, 'int', [
  'pointer', 'pointer', 'pointer', 'pointer', 'int', 'uint', 'pointer',
  'pointer', 'pointer', 'pointer'
], 'stdcall');

const waitForInputIdle = new NativeCallback((process, timeout) => {
  addEvent('wait:process=' + hex32(process.toUInt32()) +
      ':timeout=' + hex32(timeout));
  return 0;
}, 'uint', ['pointer', 'uint'], 'stdcall');

const closeHandle = new NativeCallback(object => {
  addEvent('close:handle=' + hex32(object.toUInt32()));
  return 1;
}, 'int', ['pointer'], 'stdcall');

const findWindow = new NativeCallback((className, windowName) => {
  const index = findIndex++;
  addEvent('find:index=' + hex32(index) +
      ':class=' + cString(className) + ':title=' + cString(windowName));
  if (index >= current.findResults.length ||
      (current.findResults[index] >>> 0) === 0) {
    return ptr(0);
  }
  return ptr((0x44440000 + index) >>> 0);
}, 'pointer', ['pointer', 'pointer'], 'stdcall');

const postMessage = new NativeCallback((window, message, word, longValue) => {
  addEvent('post:window=' + hex32(window.toUInt32()) +
      ':message=' + hex32(message) +
      ':word=' + hex32(word) +
      ':long=' + hex32(longValue));
  return 1;
}, 'int', ['pointer', 'uint', 'uint', 'int'], 'stdcall');

keepAlive.push(getStartupInformation, createProcess, waitForInputIdle,
               closeHandle, findWindow, postMessage);

Memory.protect(base.add(0x6000), Process.pageSize, 'rw-');
base.add(0x6000).writePointer(closeHandle);
base.add(0x6004).writePointer(createProcess);
base.add(0x6008).writePointer(getStartupInformation);
base.add(0x60f0).writePointer(findWindow);
base.add(0x60f4).writePointer(waitForInputIdle);
base.add(0x60f8).writePointer(postMessage);

const exports = {
  pause: new NativeFunction(
      module.getExportByName('CDAudioPause'),
      'uint', ['uint'], 'mscdecl'),
  play: new NativeFunction(
      module.getExportByName('CDAudioPlayTrack'),
      'uint', ['uint', 'uint', 'uint'], 'mscdecl'),
  resume: new NativeFunction(
      module.getExportByName('CDAudioResume'),
      'uint', ['uint'], 'mscdecl'),
  stop: new NativeFunction(
      module.getExportByName('CDAudioStop'),
      'uint', ['uint', 'uint'], 'mscdecl'),
  close: new NativeFunction(
      module.getExportByName('CDAudioClose'),
      'uint', [], 'mscdecl'),
  unsupported: new NativeFunction(
      module.getExportByName('CDAudioEjectMedia'),
      'uint', [], 'mscdecl'),
};
const findMp3ServiceWindow = new NativeFunction(
    base.add(0x1080), 'pointer', [], 'mscdecl');
const runDllMain = new NativeFunction(
    base.add(0x1000), 'uint', ['pointer', 'uint', 'pointer'], 'stdcall');
keepAlive.push(findMp3ServiceWindow, runDllMain);

try {
  const rows = vectors.map(vector => {
    current = vector;
    events = '';
    returns = '';
    findIndex = 0;
    base.add(0x8904).writePointer(ptr(vector.helperWindow >>> 0));
    base.add(0x8030).writeU8(vector.launchEnabled & 0xff);

    for (const operation of vector.operations.split(';')) {
      if (!operation.length) continue;
      if (operation === 'find') {
        addReturn(findMp3ServiceWindow().toUInt32());
      } else if (operation === 'pause') {
        addReturn(exports.pause(0xdead0001));
      } else if (operation.startsWith('play:')) {
        addReturn(exports.play(0xdead0001, parseInt(operation.slice(5), 16),
                               0xdead0003));
      } else if (operation === 'resume') {
        addReturn(exports.resume(0xdead0001));
      } else if (operation === 'stop') {
        addReturn(exports.stop(0xdead0001, 0xdead0002));
      } else if (operation === 'close') {
        addReturn(exports.close());
      } else if (operation === 'unsupported') {
        addReturn(exports.unsupported());
      } else if (operation === 'dllmain') {
        addReturn(runDllMain(ptr(0x11110000), 7, ptr(0x33330000)));
      }
    }

    return 'name=' + vector.name + ' returns=' + returns +
        ' events=' + events +
        ' state=' + hex32(base.add(0x8904).readPointer().toUInt32()) +
        ':' + hex32(base.add(0x8030).readU8());
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
