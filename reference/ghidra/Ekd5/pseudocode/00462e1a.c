/* Ghidra pseudocode, not original source. Address: 00462e1a */

void __fastcall FUN_00462e1a(int param_1)

{
  char *pcVar1;
  HDC hDC;
  int lParam;
  tagRECT local_18;
  undefined4 local_8;
  
  if (0 < *(int *)(param_1 + 0x14)) {
    GetClientRect(*(HWND *)(param_1 + 8),&local_18);
    local_8 = FUN_00480ff0(0);
    pcVar1 = (char *)FUN_00480fe0((local_18.right - local_18.left) *
                                  (local_18.bottom - local_18.top));
    FUN_00480ff0(local_8);
    if (pcVar1 != (char *)0x0) {
      FUN_0047cae3(*(int *)(param_1 + 0x10));
      FUN_0047e251(0,0,local_18.right - local_18.left,local_18.bottom - local_18.top,pcVar1);
      FUN_0040995f((void *)(param_1 + 0x18),(undefined4 *)pcVar1,local_18.right - local_18.left,
                   local_18.bottom - local_18.top);
      hDC = GetDC(*(HWND *)(param_1 + 8));
      lParam = FUN_00409b08((void *)(param_1 + 0x18),hDC);
      SendMessageA(*(HWND *)(param_1 + 8),0x172,0,lParam);
      ReleaseDC(*(HWND *)(param_1 + 8),hDC);
      ShowWindow(*(HWND *)(param_1 + 0xc),0);
      FUN_0047cae3(0);
      FUN_00481020(pcVar1);
    }
  }
  return;
}

