/* Ghidra pseudocode, not original source. Address: 0046c53b */

void __fastcall FUN_0046c53b(int *param_1)

{
  LPCSTR lpLibFileName;
  HBITMAP hbmImage;
  uint uVar1;
  HBITMAP hbmMask;
  WPARAM WVar2;
  int local_94 [7];
  HMODULE local_78;
  int local_74 [14];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  CHAR *local_30;
  WPARAM local_1c;
  CHAR local_18 [8];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048591e;
  local_10 = ExceptionList;
  for (local_1c = 0; (int)local_1c < 0xe; local_1c = local_1c + 1) {
    local_74[local_1c] = local_1c + -1;
  }
  ExceptionList = &local_10;
  FUN_00463cfb(param_1,0xe,(int)local_74);
  local_3c = 0xf;
  local_30 = local_18;
  for (local_1c = 0; (int)local_1c < (int)(uint)*(byte *)(param_1 + 5); local_1c = local_1c + 1) {
    wsprintfA(local_18,&DAT_0048e744,&DAT_00486ba8 + local_1c * 5);
    local_34 = (**(code **)(*param_1 + 0x14))(local_1c);
    if (local_1c == 0) {
      local_38 = 0;
    }
    else {
      local_38 = 2;
    }
    SendMessageA((HWND)param_1[4],0x101b,local_1c,(LPARAM)&local_3c);
  }
  param_1[7] = 0;
  if (DAT_004b68d0 == (HIMAGELIST)0x0) {
    DAT_004b68d0 = ImageList_Create(0x30,0x30,0xfe,0x1c,0);
    if (DAT_004b68d0 == (HIMAGELIST)0x0) {
      FUN_00474bd7(&DAT_00486ef0);
    }
    else {
      lpLibFileName = (LPCSTR)FUN_00418ed4((uint *)s_MapAtr_dll_0048e748);
      local_78 = LoadLibraryA(lpLibFileName);
      FUN_0040b830(local_94);
      local_8 = 0;
      for (local_1c = 0; (int)local_1c < 0x1c; local_1c = local_1c + 1) {
        FUN_0040971d(local_94,local_78,local_1c + 100);
        hbmMask = (HBITMAP)0x0;
        hbmImage = (HBITMAP)FUN_0040a51c(local_94);
        ImageList_Add(DAT_004b68d0,hbmImage,hbmMask);
        FUN_00409caa(local_94);
      }
      FreeLibrary(local_78);
      local_8 = 0xffffffff;
      FUN_0040b890(local_94);
    }
  }
  if (DAT_004b68d0 != (HIMAGELIST)0x0) {
    DAT_004b68d4 = DAT_004b68d4 + 1;
    SendMessageA((HWND)param_1[4],0x1003,1,(LPARAM)DAT_004b68d0);
  }
  for (local_1c = 0; (int)local_1c < 0x1c; local_1c = local_1c + 1) {
    WVar2 = local_1c;
    uVar1 = FUN_0041c3c0((int)param_1);
    FUN_00463d83(param_1,uVar1,WVar2);
  }
  FUN_004640cd(param_1);
  ExceptionList = local_10;
  return;
}

