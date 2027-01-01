const user32 = Process.getModuleByName('user32.dll');
const enumWindows = new NativeFunction(
  user32.getExportByName('EnumWindows'),
  'int', ['pointer', 'pointer'],
);
const enumChildWindows = new NativeFunction(
  user32.getExportByName('EnumChildWindows'),
  'int', ['pointer', 'pointer', 'pointer'],
);
const getWindowThreadProcessId = new NativeFunction(
  user32.getExportByName('GetWindowThreadProcessId'),
  'uint', ['pointer', 'pointer'],
);
const getWindowTextA = new NativeFunction(
  user32.getExportByName('GetWindowTextA'),
  'int', ['pointer', 'pointer', 'int'],
);
const getClassNameA = new NativeFunction(
  user32.getExportByName('GetClassNameA'),
  'int', ['pointer', 'pointer', 'int'],
);
const getDlgCtrlID = new NativeFunction(
  user32.getExportByName('GetDlgCtrlID'),
  'int', ['pointer'],
);
const getClientRect = new NativeFunction(
  user32.getExportByName('GetClientRect'),
  'int', ['pointer', 'pointer'],
);
const getDlgItem = new NativeFunction(
  user32.getExportByName('GetDlgItem'),
  'pointer', ['pointer', 'int'],
);
const getParent = new NativeFunction(
  user32.getExportByName('GetParent'),
  'pointer', ['pointer'],
);
const getAncestor = new NativeFunction(
  user32.getExportByName('GetAncestor'),
  'pointer', ['pointer', 'uint'],
);
const isWindowVisible = new NativeFunction(
  user32.getExportByName('IsWindowVisible'),
  'int', ['pointer'],
);
const isWindowEnabled = new NativeFunction(
  user32.getExportByName('IsWindowEnabled'),
  'int', ['pointer'],
);
const sendMessageA = new NativeFunction(
  user32.getExportByName('SendMessageA'),
  'int', ['pointer', 'uint', 'pointer', 'pointer'],
);
const postMessageA = new NativeFunction(
  user32.getExportByName('PostMessageA'),
  'int', ['pointer', 'uint', 'pointer', 'pointer'],
);
const endDialog = new NativeFunction(
  user32.getExportByName('EndDialog'),
  'int', ['pointer', 'int'],
);
const setFocus = new NativeFunction(
  user32.getExportByName('SetFocus'),
  'pointer', ['pointer'],
);
const showWindow = new NativeFunction(
  user32.getExportByName('ShowWindow'),
  'int', ['pointer', 'int'],
);
const enableWindow = new NativeFunction(
  user32.getExportByName('EnableWindow'),
  'int', ['pointer', 'int'],
);
const getWindowLongA = new NativeFunction(
  user32.getExportByName('GetWindowLongA'),
  'int', ['pointer', 'int'],
);
const setWindowLongA = new NativeFunction(
  user32.getExportByName('SetWindowLongA'),
  'int', ['pointer', 'int', 'pointer'],
);
const kLvmGetItemCount = 0x1004;
const kLvmGetItemTextA = 0x102d;

function safeRead(reader, fallback = null) {
  try {
    return reader();
  } catch (_error) {
    return fallback;
  }
}

function windowText(window) {
  const text = Memory.alloc(512);
  const length = safeRead(() => getWindowTextA(window, text, 512), 0);
  return length > 0 ? text.readAnsiString() : '';
}

function windowTextBytes(window) {
  const text = Memory.alloc(512);
  const length = safeRead(() => getWindowTextA(window, text, 512), 0);
  return length > 0
    ? Array.from(new Uint8Array(text.readByteArray(length)))
    : [];
}

function windowClass(window) {
  const name = Memory.alloc(256);
  return safeRead(() => getClassNameA(window, name, 256), 0) > 0
    ? name.readAnsiString()
    : '';
}

function describe(window, child = false) {
  const client = Memory.alloc(16);
  client.writeByteArray(new Array(16).fill(0));
  const hasClient = safeRead(() => getClientRect(window, client), 0) !== 0;
  return {
    handle: window.toString(),
    child,
    id: safeRead(() => getDlgCtrlID(window), -1),
    visible: safeRead(() => isWindowVisible(window), 0) !== 0,
    enabled: safeRead(() => isWindowEnabled(window), 0) !== 0,
    className: windowClass(window),
    text: windowText(window),
    textBytes: windowTextBytes(window),
    width: hasClient ? client.add(8).readS32() : 0,
    height: hasClient ? client.add(12).readS32() : 0,
  };
}

function processWindows() {
  const processId = Process.id;
  const result = [];
  const topCallback = new NativeCallback((window) => {
    const owner = Memory.alloc(4);
    getWindowThreadProcessId(window, owner);
    if (owner.readU32() !== processId) return 1;
    const top = describe(window, false);
    top.children = [];
    const childCallback = new NativeCallback((child) => {
      top.children.push(describe(child, true));
      return 1;
    }, 'int', ['pointer', 'pointer']);
    enumChildWindows(window, childCallback, ptr(0));
    result.push(top);
    return 1;
  }, 'int', ['pointer', 'pointer']);
  enumWindows(topCallback, ptr(0));
  return result;
}

function findLoadPopup() {
  const title = [0xb6, 0xc1, 0xc8, 0xa1, 0xbd, 0xf8, 0xb6, 0xc8];
  for (const window of processWindows()) {
    const bytes = window.textBytes;
    if (bytes.length === title.length &&
        title.every((value, index) => bytes[index] === value)) {
      return ptr(window.handle);
    }
  }
  return ptr(0);
}

function selectRow(popup, item) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const shown = showWindow(popup, 5);
  const shownList = showWindow(list, 5);
  const state = Memory.alloc(0x38);
  state.writeByteArray(new Array(0x38).fill(0));
  state.writeU32(8);
  state.add(4).writeS32(item);
  state.add(8).writeS32(0);
  state.add(12).writeU32(3);
  state.add(16).writeU32(3);
  const selected = sendMessageA(list, 0x102b, ptr(item), state);
  const selectedItem = sendMessageA(
    list, 0x100c, ptr(-1), ptr(2),
  );
  const ensuredVisible = sendMessageA(list, 0x1013, ptr(item), ptr(1));
  const itemRect = Memory.alloc(16);
  itemRect.writeByteArray(new Array(16).fill(0));
  const gotRect = sendMessageA(list, 0x100e, ptr(item), itemRect);
  const left = itemRect.readS32();
  const top = itemRect.add(4).readS32();
  const right = itemRect.add(8).readS32();
  const bottom = itemRect.add(12).readS32();
  const x = Math.trunc((left + right) / 2);
  const y = Math.trunc((top + bottom) / 2);
  const point = ptr(((y & 0xffff) << 16) | (x & 0xffff));
  const focused = setFocus(list);
  const focusMessage = sendMessageA(list, 0x0007, ptr(0), ptr(0));
  const mouseDown = sendMessageA(list, 0x0201, ptr(1), point);
  const mouseUp = sendMessageA(list, 0x0202, ptr(0), point);
  const doubleDown = sendMessageA(list, 0x0203, ptr(1), point);
  const doubleUp = sendMessageA(list, 0x0202, ptr(0), point);
  const parent = getParent(list);
  const root = getAncestor(list, 2);
  const notice = Memory.alloc(0x50);
  notice.writeByteArray(new Array(0x50).fill(0));
  notice.writePointer(list);
  notice.add(4).writeS32(0x05cf);
  notice.add(8).writeS32(-101);
  notice.add(12).writeS32(item);
  notice.add(16).writeU32(0);
  notice.add(32).writeS32(0x20);
  notice.add(36).writeS32(0x10);
  const notified = sendMessageA(parent, 0x004e, list, notice);
  const notifiedRoot = root.equals(parent)
    ? notified
    : sendMessageA(root, 0x004e, list, notice);
  notice.add(8).writeS32(-114);
  const clicked = sendMessageA(root, 0x004e, list, notice);
  const commanded = sendMessageA(
    root, 0x0111, ptr(1), ptr(0),
  );
  return {
    popup: popup.toString(),
    shown,
    shownList,
    list: list.toString(),
    parent: parent.toString(),
    root: root.toString(),
    selected,
    ensuredVisible,
    selectedItem,
    gotRect,
    rect: {left, top, right, bottom, x, y},
    focused: focused.toString(),
    focusMessage,
    mouseDown,
    mouseUp,
    doubleDown,
    doubleUp,
  };
}

function listItems(popup) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const count = sendMessageA(list, kLvmGetItemCount, ptr(0), ptr(0));
  const items = [];
  for (let index = 0; index < count; ++index) {
    const text = Memory.alloc(512);
    text.writeByteArray(new Array(512).fill(0));
    const item = Memory.alloc(0x3c);
    item.writeByteArray(new Array(0x3c).fill(0));
    item.writeU32(1);
    item.add(4).writeS32(index);
    item.add(8).writeS32(0);
    item.add(16).writePointer(text);
    item.add(20).writeS32(256);
    const read = sendMessageA(
      list, kLvmGetItemTextA, ptr(index), item,
    );
    items.push({index, read, text: text.readAnsiString()});
  }
  return {list: list.toString(), count, items};
}

function notifyDoubleClick(popup, item) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const state = Memory.alloc(0x38);
  state.writeByteArray(new Array(0x38).fill(0));
  state.writeU32(3);
  state.add(4).writeU32(3);
  state.add(12).writeU32(3);
  state.add(16).writeU32(3);
  const selected = sendMessageA(list, 0x102b, ptr(item), state);
  const notice = Memory.alloc(0x20);
  notice.writeByteArray(new Array(0x20).fill(0));
  notice.writePointer(list);
  notice.add(4).writeS32(0x05cf);
  notice.add(8).writeS32(-114);
  notice.add(12).writeS32(item);
  notice.add(16).writeS32(0);
  const parent = getParent(list);
  const notified = sendMessageA(parent, 0x004e, list, notice);
  return {
    list: list.toString(), parent: parent.toString(),
    item, selected, notified,
  };
}

function activateItem(popup, item) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  showWindow(popup, 5);
  showWindow(list, 5);
  const state = Memory.alloc(0x38);
  state.writeByteArray(new Array(0x38).fill(0));
  state.writeU32(3);
  state.add(4).writeU32(3);
  state.add(12).writeU32(3);
  state.add(16).writeU32(3);
  const selected = sendMessageA(list, 0x102b, ptr(item), state);
  const focused = setFocus(list);
  const keyDown = sendMessageA(
    list, 0x0100, ptr(13), ptr(0x001c0001),
  );
  const keyUp = sendMessageA(
    list, 0x0101, ptr(13), ptr(0xc01c0001),
  );
  return {
    list: list.toString(), item, selected,
    focused: focused.toString(), keyDown, keyUp,
  };
}

function rawNotify(popup, item, code) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const state = Memory.alloc(0x38);
  state.writeByteArray(new Array(0x38).fill(0));
  state.writeU32(3);
  state.add(4).writeU32(3);
  state.add(12).writeU32(0xf);
  state.add(16).writeU32(0xf);
  const selected = sendMessageA(list, 0x102b, ptr(item), state);
  const parent = getParent(list);
  const notice = Memory.alloc(0x20);
  notice.writeByteArray(new Array(0x20).fill(0));
  notice.writePointer(list);
  notice.add(4).writeS32(0x05cf);
  notice.add(8).writeS32(code);
  notice.add(12).writeS32(item);
  notice.add(16).writeS32(0);
  const notified = sendMessageA(parent, 0x004e, list, notice);
  return {list: list.toString(), parent: parent.toString(), selected,
    notified, code, item};
}

function selectOnly(popup, item) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const state = Memory.alloc(20);
  state.writeByteArray(new Array(20).fill(0));
  state.writeU32(8);
  state.add(4).writeS32(item);
  state.add(8).writeS32(0);
  state.add(12).writeU32(3);
  state.add(16).writeU32(3);
  const selected = sendMessageA(list, 0x102b, ptr(item), state);
  const selectedItem = sendMessageA(list, 0x100c, ptr(-1), ptr(2));
  return {list: list.toString(), item, selected, selectedItem};
}

const listControlLookup = new NativeFunction(
  Process.getModuleByName('Ekd5.exe').base.add(0x0046d1d5 - 0x400000),
  'uint', ['uint'],
);
const confirmTextDialog = new NativeFunction(
  Process.getModuleByName('Ekd5.exe').base.add(0x0041ac86 - 0x400000),
  'void', ['pointer', 'uint'], 'thiscall',
);

function postNativeLoadSchedule(popupValue, itemValue) {
  const popup = ptr(popupValue);
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const outer = ptr(listControlLookup(popup.toUInt32()));
  if (outer.isNull()) return { error: 'dialog-container-unavailable' };

  const state = Memory.alloc(0x38);
  state.writeByteArray(new Array(0x38).fill(0));
  state.writeU32(8);
  state.add(4).writeS32(itemValue);
  state.add(8).writeS32(0);
  state.add(12).writeU32(3);
  state.add(16).writeU32(3);
  const selected = sendMessageA(list, 0x102b, ptr(itemValue), state);
  const selectedItem = sendMessageA(list, 0x100c, ptr(-1), ptr(2));

  const windowProc = ptr(getWindowLongA(popup, -4) >>> 0);
  const message = 0x8000 + 0x45;
  let callback = null;
  callback = new NativeCallback((window, id, wparam, lparam) => {
    if (!window.equals(popup) || (id >>> 0) !== message) return 0;
    setWindowLongA(popup, -4, windowProc);
    const target = outer.add(0x0c);
    send({
      type: 'scheduled-native-load',
      popup: popup.toString(),
      target: target.toString(),
      item: itemValue,
    });
    try {
      // Runs on the game UI thread. The unmodified native dialog owner opens
      // the confirmation through 0x00474B0F and then continues through the
      // exact 0x0041AD06 load path after the user accepts it.
      confirmTextDialog(target, itemValue);
      send({type: 'scheduled-native-load-complete', item: itemValue});
    } catch (error) {
      send({type: 'scheduled-native-load-error', error: String(error)});
    }
    callback = null;
    return 0;
  }, 'int', ['pointer', 'uint', 'pointer', 'pointer']);
  setWindowLongA(popup, -4, callback);
  const posted = postMessageA(popup, message, ptr(itemValue), ptr(0));
  return {
    popup: popup.toString(), list: list.toString(), outer: outer.toString(),
    item: itemValue, selected, selectedItem, message, posted,
  };
}

function activateSelection(popup) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const parent = getParent(list);
  const controlId = getDlgCtrlID(list);
  const selectedItem = sendMessageA(list, 0x100c, ptr(-1), ptr(2));
  const root = getAncestor(list, 2);
  return {
    list: list.toString(),
    parent: parent.toString(),
    root: root.toString(),
    controlId,
    selectedItem,
  };
}

function activateExistingSelection(popup, item) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const parent = getParent(list);
  const root = getAncestor(list, 2);
  const notice = Memory.alloc(0x50);
  notice.writeByteArray(new Array(0x50).fill(0));
  notice.writePointer(list);
  notice.add(4).writeS32(0x05cf);
  notice.add(8).writeS32(-101);
  notice.add(12).writeS32(item);
  notice.add(16).writeU32(0);
  notice.add(32).writeS32(0x20);
  notice.add(36).writeS32(0x10);
  const notified = sendMessageA(parent, 0x004e, list, notice);
  const notifiedRoot = root.equals(parent)
    ? notified
    : sendMessageA(root, 0x004e, list, notice);
  notice.add(8).writeS32(-114);
  const clicked = sendMessageA(root, 0x004e, list, notice);
  const commanded = sendMessageA(root, 0x0111, ptr(1), ptr(0));
  return {
    list: list.toString(), parent: parent.toString(), root: root.toString(),
    item, notified, notifiedRoot, clicked, commanded,
  };
}

function listGeometry(popup, item) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  const rect = Memory.alloc(16);
  rect.writeByteArray(new Array(16).fill(0));
  const gotRect = sendMessageA(list, 0x100e, ptr(item), rect);
  const origin = Memory.alloc(8);
  origin.writeByteArray(new Array(8).fill(0));
  const gotOrigin = sendMessageA(list, 0x1029, ptr(0), origin);
  const topIndex = sendMessageA(list, 0x1027, ptr(0), ptr(0));
  const selected = sendMessageA(list, 0x100c, ptr(-1), ptr(2));
  return {
    list: list.toString(), item, gotRect, gotOrigin, topIndex, selected,
    rect: {
      left: rect.readS32(), top: rect.add(4).readS32(),
      right: rect.add(8).readS32(), bottom: rect.add(12).readS32(),
    },
    origin: {x: origin.readS32(), y: origin.add(4).readS32()},
  };
}

function clickRow(popup, item) {
  const list = getDlgItem(popup, 0x05cf);
  if (list.isNull()) return { error: 'list-not-found' };
  showWindow(popup, 5);
  showWindow(list, 5);
  const state = Memory.alloc(0x38);
  state.writeByteArray(new Array(0x38).fill(0));
  state.writeU32(3);
  state.add(4).writeU32(3);
  state.add(12).writeU32(3);
  state.add(16).writeU32(3);
  const selected = sendMessageA(list, 0x102b, ptr(item), state);
  const rect = Memory.alloc(16);
  rect.writeByteArray(new Array(16).fill(0));
  const gotRect = sendMessageA(list, 0x100e, ptr(item), rect);
  const left = rect.readS32();
  const top = rect.add(4).readS32();
  const right = rect.add(8).readS32();
  const bottom = rect.add(12).readS32();
  const x = Math.trunc((left + right) / 2);
  const y = Math.trunc((top + bottom) / 2);
  const point = ptr(((y & 0xffff) << 16) | (x & 0xffff));
  const mouseDown = sendMessageA(list, 0x0201, ptr(1), point);
  const mouseUp = sendMessageA(list, 0x0202, ptr(0), point);
  return {
    list: list.toString(), item, selected, gotRect,
    point: point.toString(), mouseDown, mouseUp,
  };
}

rpc.exports = {
  gameWindow() {
    return ptr(0x004b6a68).readPointer().toString();
  },
  enableWindow(handle, enabled) {
    return enableWindow(ptr(handle), enabled ? 1 : 0);
  },
  menu(id) {
    const game = ptr(0x004b6a68).readPointer();
    return postMessageA(game, 0x0111, ptr(id >>> 0), ptr(0));
  },
  windows() {
    return processWindows();
  },
  post(handle, message, wparam, lparam) {
    return postMessageA(
      ptr(handle), message >>> 0,
      ptr(wparam >>> 0), ptr(lparam >>> 0),
    );
  },
  findLoadPopup() {
    return findLoadPopup().toString();
  },
  select(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return selectRow(popup, item >>> 0);
  },
  items() {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return listItems(popup);
  },
  selectSlot(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return selectOnly(popup, item >>> 0);
  },
  scheduleNativeLoad(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return postNativeLoadSchedule(popup, item >>> 0);
  },
  activateSelection() {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return activateSelection(popup);
  },
  activateselection() {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return activateSelection(popup);
  },
  activateExisting(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return activateExistingSelection(popup, item >>> 0);
  },
  activateexisting(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return activateExistingSelection(popup, item >>> 0);
  },
  notifyDouble(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return notifyDoubleClick(popup, item >>> 0);
  },
  notifydouble(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return notifyDoubleClick(popup, item >>> 0);
  },
  notifycode(code, item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return rawNotify(popup, item >>> 0, code | 0);
  },
  activate(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return activateItem(popup, item >>> 0);
  },
  geometry(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return listGeometry(popup, item >>> 0);
  },
  click(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    return clickRow(popup, item >>> 0);
  },
  doubleclick(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    const list = getDlgItem(popup, 0x05cf);
    if (list.isNull()) return { error: 'list-not-found' };
    showWindow(popup, 5);
    showWindow(list, 5);
    const itemRect = Memory.alloc(16);
    itemRect.writeByteArray(new Array(16).fill(0));
    sendMessageA(list, 0x100e, ptr(item >>> 0), itemRect);
    const x = Math.trunc((itemRect.readS32() + itemRect.add(8).readS32()) / 2);
    const y = Math.trunc((itemRect.add(4).readS32() + itemRect.add(12).readS32()) / 2);
    const point = ptr(((y & 0xffff) << 16) | (x & 0xffff));
    setFocus(list);
    sendMessageA(list, 0x102b, ptr(item >>> 0), ptr(0));
    const down1 = sendMessageA(list, 0x0201, ptr(1), point);
    const up1 = sendMessageA(list, 0x0202, ptr(0), point);
    const down2 = sendMessageA(list, 0x0203, ptr(1), point);
    const up2 = sendMessageA(list, 0x0202, ptr(0), point);
    return { list: list.toString(), item, x, y, down1, up1, down2, up2 };
  },
  postdoubleclick(item) {
    const popup = findLoadPopup();
    if (popup.isNull()) return { error: 'load-dialog-not-found' };
    const list = getDlgItem(popup, 0x05cf);
    if (list.isNull()) return { error: 'list-not-found' };
    const state = Memory.alloc(20);
    state.writeByteArray(new Array(20).fill(0));
    state.writeU32(8);
    state.add(4).writeS32(item >>> 0);
    state.add(12).writeU32(3);
    state.add(16).writeU32(3);
    const selected = sendMessageA(list, 0x102b, ptr(item >>> 0), state);
    const itemRect = Memory.alloc(16);
    itemRect.writeByteArray(new Array(16).fill(0));
    sendMessageA(list, 0x100e, ptr(item >>> 0), itemRect);
    const x = Math.trunc((itemRect.readS32() + itemRect.add(8).readS32()) / 2);
    const y = Math.trunc((itemRect.add(4).readS32() + itemRect.add(12).readS32()) / 2);
    const point = ptr(((y & 0xffff) << 16) | (x & 0xffff));
    const down1 = postMessageA(list, 0x0201, ptr(1), point);
    const up1 = postMessageA(list, 0x0202, ptr(0), point);
    const down2 = postMessageA(list, 0x0203, ptr(1), point);
    const up2 = postMessageA(list, 0x0202, ptr(0), point);
    return { list: list.toString(), item, x, y, selected, down1, up1, down2, up2 };
  },
  skipAudioStop() {
    const branch = Process.getModuleByName('Ekd5.exe')
      .base.add(0x0041b100 - 0x400000);
    Memory.protect(branch, 5, 'rwx');
    branch.writeByteArray([0xe9, 0x05, 0x00, 0x00, 0x00]);
    return branch.toString();
  },
  threads() {
    return Process.enumerateThreads().map(thread => ({
      id: thread.id,
      state: thread.state,
      pc: safeRead(() => thread.context.pc.toString(), null),
      backtrace: safeRead(
        () => Thread.backtrace(thread.context, Backtracer.ACCURATE)
          .map(value => value.toString()),
        []),
    }));
  },
  state() {
    const module = Process.getModuleByName('Ekd5.exe').base;
    const at = value => module.add(value - 0x400000);
    return {
      candidates: Array.from(
        {length: 16}, (_, index) =>
          safeRead(() => at(0x48b350).add(index * 4).readU32(), null)),
      pending: safeRead(() => at(0x492f90).add(8).readU32(), null),
      stream: safeRead(() => at(0x492f90).add(12).readU32(), null),
      record: safeRead(() => at(0x492f90).add(32).readU32(), null),
      statePointer: safeRead(() => at(0x496f60).readU32(), null),
      manager: safeRead(() => at(0x4b6a68).readU32(), null),
      global: Array.from(
        {length: 16}, (_, index) =>
          safeRead(() => at(0x4b0770).add(index).readU8(), null)),
    };
  },
  vtable() {
    const base = Process.getModuleByName('Ekd5.exe').base;
    const table = base.add(0x00486640 - 0x400000);
    const slots = Array.from({length: 24}, (_, index) =>
      safeRead(() => table.add(index * 4).readPointer().toString(), null));
    return {table: table.toString(), slots};
  },
  accept(handle) {
    const window = ptr(handle);
    return postMessageA(window, 0x0111, ptr(1), ptr(0));
  },
  command(handle, id) {
    const window = ptr(handle);
    return postMessageA(window, 0x0111, ptr(id >>> 0), ptr(0));
  },
  enddialog(handle, result) {
    return endDialog(ptr(handle), result | 0);
  },
  buttonClick(handle) {
    const window = ptr(handle);
    return postMessageA(window, 0x00f5, ptr(0), ptr(0));
  },
  buttonclick(handle) {
    const window = ptr(handle);
    return postMessageA(window, 0x00f5, ptr(0), ptr(0));
  },
  close(handle, result = 0) {
    return endDialog(ptr(handle), result | 0);
  },
};

send({ type: 'ready', pid: Process.id });
