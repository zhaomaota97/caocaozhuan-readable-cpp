const vectors = __VECTORS__;
const keepAlive = [];
const moduleBase = Process.getModuleByName('Ekd5.exe').base;
let current = null;
let events = '';

function address(va) { return moduleBase.add(va - 0x400000); }
function hex32(value) { return (value >>> 0).toString(16).padStart(8, '0'); }
function event(text) { events += text + ';'; }

function hexBytes(pointer) {
  if (pointer.isNull()) return 'null';
  let result = '';
  for (let index = 0; index < 0x400; index += 1) {
    const value = pointer.add(index).readU8();
    if (value === 0) break;
    result += value.toString(16).padStart(2, '0');
  }
  return result.length === 0 ? '-' : result;
}

const getVersion = new NativeCallback(() => {
  event('version');
  return current.version >>> 0;
}, 'uint', [], 'stdcall');
const getCommandLine = new NativeCallback(() => {
  event('command-line');
  if (!current.commandLinePresent) return ptr(0);
  return current.commandLinePointer;
}, 'pointer', [], 'stdcall');
const getStartupInformation = new NativeCallback(information => {
  event('startup-information');
  information.add(0x2c).writeU32(current.startupFlags >>> 0);
  information.add(0x30).writeU16(current.showWindow & 0xffff);
}, 'void', ['pointer'], 'stdcall');
const getModule = new NativeCallback(() => {
  event('module');
  return ptr(0x22220000);
}, 'pointer', ['pointer'], 'stdcall');

const initializeHeap = new NativeCallback(() => {
  event('heap');
  return current.heapResult >>> 0;
}, 'uint', [], 'mscdecl');
const reportRuntimeMessage = new NativeCallback(message => {
  event('runtime-message:' + hex32(message));
}, 'void', ['uint'], 'mscdecl');
const initializeIoHandles = new NativeCallback(() => {
  event('io-handles');
}, 'void', [], 'mscdecl');
const initializeCodePage = new NativeCallback(() => {
  event('code-page');
}, 'void', [], 'mscdecl');
const convertEnvironment = new NativeCallback(() => {
  event('environment');
  return current.environmentPresent ? ptr(0x33330000) : ptr(0);
}, 'pointer', [], 'mscdecl');
const exitWithStatus = new NativeCallback(code => {
  event('exit-status:' + hex32(code));
  return 0;
}, 'uint', ['uint'], 'mscdecl');
const initializeCommandLine = new NativeCallback(() => {
  event('command-line-initialization');
}, 'void', [], 'mscdecl');
const buildEnvironmentTable = new NativeCallback(() => {
  event('environment-table');
}, 'void', [], 'mscdecl');
const initializeApplication = new NativeCallback(() => {
  event('application-initialization');
}, 'void', [], 'mscdecl');
const testLeadByte = new NativeCallback(encodedByte => {
  const value = Number(encodedByte) & 0xff;
  const result = current.leadBytes.indexOf(value) !== -1;
  event('lead-byte:' + hex32(encodedByte) + ':' + (result ? '1' : '0'));
  return result ? 1 : 0;
}, 'int', ['uint'], 'mscdecl');
const runApplication = new NativeCallback((instance, showCommand, commandTail,
                                           startupInformation) => {
  event('application:instance=' + hex32(instance.toUInt32()) +
        ':show-command=' + hex32(showCommand) +
        ':tail=' + hexBytes(ptr(commandTail)) +
        ':startup-information=' + hex32(startupInformation));
  return current.applicationResult >>> 0;
}, 'uint', ['pointer', 'uint', 'uint', 'uint'], 'stdcall');
const exitAfterException = new NativeCallback(code => {
  event('exception-exit:' + hex32(code));
  return current.applicationResult >>> 0;
}, 'uint', ['uint'], 'mscdecl');

keepAlive.push(getVersion, getCommandLine, getStartupInformation, getModule,
               initializeHeap, reportRuntimeMessage, initializeIoHandles,
               initializeCodePage,
               convertEnvironment, exitWithStatus, initializeCommandLine,
               buildEnvironmentTable, initializeApplication, testLeadByte,
               runApplication, exitAfterException);

address(0x4861a0).writePointer(getVersion);
address(0x4861a4).writePointer(getCommandLine);
address(0x4861a8).writePointer(getStartupInformation);
address(0x4861ac).writePointer(getModule);
Interceptor.replace(address(0x483bc0), initializeHeap);
Interceptor.replace(address(0x4819b0), reportRuntimeMessage);
Interceptor.replace(address(0x4839c0), initializeIoHandles);
Interceptor.replace(address(0x4839b0), initializeCodePage);
Interceptor.replace(address(0x483370), convertEnvironment);
Interceptor.replace(address(0x481630), exitWithStatus);
Interceptor.replace(address(0x4830c0), initializeCommandLine);
Interceptor.replace(address(0x482fd0), buildEnvironmentTable);
Interceptor.replace(address(0x481600), initializeApplication);
Interceptor.replace(address(0x482f70), testLeadByte);
Interceptor.replace(address(0x4755b4), runApplication);
Interceptor.replace(address(0x481650), exitAfterException);

const runProcessStartup = new NativeFunction(
    address(0x4817e0), 'uint', [], 'mscdecl');
keepAlive.push(runProcessStartup);

try {
  const rows = vectors.map(vector => {
    current = vector;
    events = '';
    if (vector.commandLinePresent) {
      current.commandLinePointer = Memory.alloc(vector.commandLineBytes.length + 1);
      current.commandLinePointer.writeByteArray(vector.commandLineBytes);
      current.commandLinePointer.add(vector.commandLineBytes.length).writeU8(0);
    } else {
      current.commandLinePointer = ptr(0);
    }
    const result = runProcessStartup();
    const command = address(0x4bd888).readPointer();
    return 'name=' + vector.name + ' ret=' + hex32(result) +
        ' events=' + events +
        ' version=' + hex32(address(0x4bcc60).readU32()) + ':' +
        hex32(address(0x4bcc64).readU32()) + ':' +
        hex32(address(0x4bcc5c).readU32()) + ':' +
        hex32(address(0x4bcc58).readU32()) +
        ' command=' + hexBytes(command);
  });
  send({done: true, rows});
} catch (error) {
  send({error: error.stack || String(error)});
}
