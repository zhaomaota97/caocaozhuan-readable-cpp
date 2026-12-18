/* Ghidra pseudocode, not original source. Address: 0045e3f9 */

void __fastcall FUN_0045e3f9(int param_1)

{
  byte *pbVar1;
  size_t sVar2;
  size_t sVar3;
  int local_70;
  undefined1 local_6c [11];
  undefined1 local_61 [57];
  uint local_28 [3];
  byte local_1c;
  undefined1 local_18 [20];
  
  FUN_0047cae3(7);
  FUN_0041e5db();
  pbVar1 = (byte *)FUN_0047fa40((void *)(param_1 + 0x74),0,0,4);
  FUN_0047e09b((byte *)0x12c,(HGLOBAL)0xf4,0x5a,0x2a,pbVar1);
  FUN_00480422(local_6c,&DAT_004b5f7c);
  FUN_00480422(local_61,&DAT_0048e474);
  for (local_28[2] = 2; (int)local_28[2] < 6; local_28[2] = local_28[2] + 1) {
    sVar2 = _strlen(&DAT_00486790);
    sVar3 = _strlen(*(char **)(local_28[2] * 4 + 0x4867b0));
    local_28[0] = (-sVar3 - sVar2) + 9 >> 1;
    sVar2 = _strlen(&DAT_00486790);
    sVar3 = _strlen(*(char **)(local_28[2] * 4 + 0x4867b0));
    local_28[1] = ((-sVar3 - sVar2) + 8) - local_28[0];
    for (local_70 = 0; local_70 < 2; local_70 = local_70 + 1) {
      _memset(local_18 + local_70 * 10,0x20,local_28[local_70]);
      local_18[local_28[local_70] + local_70 * 10] = 0;
    }
    FUN_00480422(local_6c + local_28[2] * 0xb,s_<_s_s_s>_s_0048e47c);
  }
  pbVar1 = (byte *)FUN_0047fa40((void *)(param_1 + 0x74),0,0,4);
  FUN_0047e09b((byte *)0x12c,(HGLOBAL)0xf4,0x5a,0x2a,pbVar1);
  for (local_28[2] = 0; (int)local_28[2] < 2; local_28[2] = local_28[2] + 1) {
    if (*(int *)(&DAT_0048e3b0 + local_28[2] * 4) == DAT_0048e3a8) {
      local_1c = 0x12;
    }
    else {
      local_1c = 0x18;
    }
    if (local_28[2] == *(byte *)(param_1 + 0x104)) {
      FUN_0045e158(local_28[2],local_6c + *(int *)(&DAT_0048e3b0 + local_28[2] * 4) * 0xb,local_1c,1
                  );
    }
    else {
      FUN_0045e158(local_28[2],local_6c + *(int *)(&DAT_0048e3b0 + local_28[2] * 4) * 0xb,0x1f,1);
      FUN_0045e158(local_28[2],local_6c + *(int *)(&DAT_0048e3b0 + local_28[2] * 4) * 0xb,local_1c,0
                  );
    }
  }
  FUN_0041e5f6();
  FUN_0047cae3(0);
  return;
}

