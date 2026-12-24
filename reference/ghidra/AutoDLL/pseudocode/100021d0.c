/* Ghidra pseudocode, not original source. Address: 100021d0 */


void __cdecl FUN_100021d0(int param_1)

{
  HWND hWndParent;
  HINSTANCE pHVar1;
  HWND pHVar2;
  HGDIOBJ pvVar3;
  BOOL BVar4;
  LPARAM LVar5;
  
  pHVar2 = CreateWindowExW(0,L"STATIC",L"兵种",0x50000000,0xc,10,0x140,0x14,DAT_1001ef08,
                           (HMENU)0xffffffff,DAT_1001ef0c,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar2 = CreateWindowExW(0x200,L"LISTBOX",L"",0x50a10101,0xc,0x20,0x168,0x1b6,DAT_1001ef08,
                           (HMENU)0x3e9,DAT_1001ef0c,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar1 = DAT_1001ef0c;
  hWndParent = DAT_1001ef08;
  *(HWND *)(param_1 + 8) = pHVar2;
  pHVar2 = CreateWindowExW(0,L"STATIC",L"攻击范围形状编号 (0-31)",0x50000000,0x184,0x20,0xd2
                           ,0x14,hWndParent,(HMENU)0xffffffff,pHVar1,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar2 = CreateWindowExW(0x200,L"EDIT",L"0",0x50812080,0x184,0x38,0x78,0x1a,DAT_1001ef08,
                           (HMENU)0x3ea,DAT_1001ef0c,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar1 = DAT_1001ef0c;
  *(HWND *)(param_1 + 0xc) = pHVar2;
  pHVar2 = CreateWindowExW(0,L"STATIC",
                           L"请注意：这里修改的是原版目标形状编号，不是简单半径。\n\n修改仅作用于当前游戏进程，重新选择单位后刷新范围。\n\n特殊武器对攻击范围的覆盖仍按原版逻辑生效。"
                           ,0x50000000,0x184,0x60,0xd2,0xa0,DAT_1001ef08,(HMENU)0xffffffff,pHVar1,
                           (LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar2 = CreateWindowExW(0,L"BUTTON",L"应用",0x50010000,0x184,0x10c,0x60,0x1e,DAT_1001ef08,
                           (HMENU)0x3eb,DAT_1001ef0c,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar1 = DAT_1001ef0c;
  *(HWND *)(param_1 + 0x10) = pHVar2;
  pHVar2 = CreateWindowExW(0,L"BUTTON",L"恢复所选",0x50010000,0x1ec,0x10c,0x6a,0x1e,DAT_1001ef08
                           ,(HMENU)0x3ec,pHVar1,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar1 = DAT_1001ef0c;
  *(HWND *)(param_1 + 0x14) = pHVar2;
  pHVar2 = CreateWindowExW(0,L"BUTTON",L"恢复全部",0x50010000,0x184,0x132,0x60,0x1e,DAT_1001ef08
                           ,(HMENU)0x3ed,pHVar1,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar1 = DAT_1001ef0c;
  *(HWND *)(param_1 + 0x18) = pHVar2;
  pHVar2 = CreateWindowExW(0,L"BUTTON",L"关闭",0x50010000,0x1ec,0x132,0x6a,0x1e,DAT_1001ef08,
                           (HMENU)0x3ee,pHVar1,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  pHVar2 = CreateWindowExW(0,L"STATIC",L"",0x50008000,0xc,0x1de,0x24a,0x16,DAT_1001ef08,(HMENU)0x3ef
                           ,DAT_1001ef0c,(LPVOID)0x0);
  if (pHVar2 != (HWND)0x0) {
    LVar5 = 1;
    pvVar3 = GetStockObject(0x11);
    SendMessageW(pHVar2,0x30,(WPARAM)pvVar3,LVar5);
  }
  *(HWND *)(param_1 + 0x1c) = pHVar2;
  if (*(char *)(param_1 + 4) == '\0') {
    EnableWindow(*(HWND *)(param_1 + 0x10),0);
    EnableWindow(*(HWND *)(param_1 + 0x14),0);
    EnableWindow(*(HWND *)(param_1 + 0x18),0);
    BVar4 = IsWindow(*(HWND *)(param_1 + 0x1c));
    if (BVar4 != 0) {
      SetWindowTextW(*(HWND *)(param_1 + 0x1c),
                     L"未检测到 Ekd5.exe 兵种表，当前窗口处于只读模式。");
      return;
    }
  }
  else {
    BVar4 = IsWindow(pHVar2);
    if (BVar4 != 0) {
      SetWindowTextW(*(HWND *)(param_1 + 0x1c),
                     L"选择一个兵种，修改范围形状编号后点击“应用”。");
    }
  }
  return;
}

