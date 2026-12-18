/* Ghidra pseudocode, not original source. Address: 0041a518 */

void __fastcall FUN_0041a518(void *param_1)

{
  int iVar1;
  LRESULT LVar2;
  uint uVar3;
  WPARAM WVar4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  char local_1b4;
  undefined1 uStack_1b3;
  ushort uStack_1b2;
  byte local_1b0;
  undefined1 auStack_1af [22];
  undefined1 local_199 [25];
  undefined4 local_180;
  int local_17c;
  uint local_178;
  undefined4 local_174;
  undefined4 local_170;
  int local_16c;
  undefined *local_168;
  WPARAM local_154;
  undefined1 local_150 [2];
  uint local_14e;
  uint local_114;
  undefined1 local_110 [204];
  tagRECT local_44;
  int local_34;
  uint local_30 [8];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004851db;
  local_10 = ExceptionList;
  local_1c0 = 0;
  local_1bc = 1;
  local_1b8 = 2;
  ExceptionList = &local_10;
  FUN_00463cfb(param_1,3,(int)&local_1c0);
  local_174 = 0xf;
  GetClientRect(*(HWND *)((int)param_1 + 0x10),&local_44);
  local_17c = local_44.right - local_44.left;
  for (local_154 = 0; (int)local_154 < (int)(uint)*(byte *)((int)param_1 + 0x14);
      local_154 = local_154 + 1) {
    local_168 = &DAT_00497748;
    iVar1 = *(int *)(*(int *)((int)param_1 + 0x18) + local_154 * 4);
    if (iVar1 == 0) {
      local_170 = 0;
      LVar2 = SendMessageA(*(HWND *)((int)param_1 + 0x10),0x1011,0,0x48b518);
      local_16c = LVar2 + 0xc;
      local_17c = local_17c - local_16c;
    }
    else if (iVar1 == 1) {
      local_170 = 2;
      LVar2 = SendMessageA(*(HWND *)((int)param_1 + 0x10),0x1011,0,0x48b520);
      local_16c = LVar2 + 0xc;
      local_17c = local_17c - local_16c;
    }
    else if (iVar1 == 2) {
      local_170 = 0;
      local_16c = local_17c;
    }
    SendMessageA(*(HWND *)((int)param_1 + 0x10),0x101b,local_154,(LPARAM)&local_174);
  }
  FUN_00403320(&local_34);
  local_8 = 0;
  local_180 = 0;
  for (local_114 = 0; local_114 < 10; local_114 = local_114 + 1) {
    local_1b4 = '\0';
    FUN_0041a995((char *)local_30,local_114,0);
    FUN_00418f5c(&local_34,local_30,0);
    FUN_00419167(&local_34,&local_1b4,0x31);
    FUN_004192c5(&local_34);
    FUN_0041a995((char *)local_30,local_114,2);
    FUN_00418f5c(&local_34,local_30,0);
    FUN_00419167(&local_34,local_150,0x32);
    FUN_004192c5(&local_34);
    if (local_1b4 == '\0') {
      *(undefined4 *)((int)param_1 + local_114 * 4 + 0x50) = 0;
      wsprintfA((LPSTR)((int)param_1 + local_114 * 0x32 + 0x78),PTR_DAT_0048b514);
    }
    else {
      *(uint *)((int)param_1 + local_114 * 4 + 0x50) = CONCAT21(uStack_1b2,uStack_1b3) & 0xff;
      if ((uStack_1b2 & 0xff) == 3) {
        local_178 = (uint)local_1b0;
        if (local_178 < 0x3a) {
          FUN_0040bfa4(local_110,local_178);
        }
        wsprintfA((LPSTR)((int)param_1 + local_114 * 0x32 + 0x78),&DAT_0048b538,auStack_1af,
                  local_199,local_14e & 0xff);
      }
      else if ((uStack_1b2 & 0xff) == 4) {
        local_178 = (uint)local_1b0;
        if (local_178 < 0x3a) {
          FUN_0040bfa4(local_110,local_178);
        }
        wsprintfA((LPSTR)((int)param_1 + local_114 * 0x32 + 0x78),&DAT_0048b550,auStack_1af,
                  local_199);
      }
      else {
        wsprintfA((LPSTR)((int)param_1 + local_114 * 0x32 + 0x78),s__s__s_0048b564,auStack_1af,
                  local_199);
      }
    }
  }
  FUN_0046436d((int)param_1);
  for (local_154 = 0; (int)local_154 < 10; local_154 = local_154 + 1) {
    WVar4 = local_154;
    uVar3 = FUN_0041c3c0((int)param_1);
    FUN_00463d83(param_1,uVar3,WVar4);
  }
  local_8 = 0xffffffff;
  FUN_00418f49(&local_34);
  ExceptionList = local_10;
  return;
}

