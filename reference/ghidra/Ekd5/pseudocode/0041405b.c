/* Ghidra pseudocode, not original source. Address: 0041405b */

undefined4 __cdecl FUN_0041405b(void *param_1)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined2 extraout_var;
  undefined2 uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined8 uVar6;
  int local_28;
  int local_24;
  undefined2 local_1c [2];
  int local_18;
  int local_14;
  uint local_10;
  undefined2 local_c;
  undefined2 uStack_a;
  undefined2 local_8;
  undefined2 uStack_6;
  
  uVar2 = FUN_004183f7(param_1,4);
  _local_8 = CONCAT22(uStack_6,(short)uVar2);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar2 = FUN_004183f7(param_1,4);
    _local_c = CONCAT22(uStack_a,(short)uVar2);
    if ((uVar2 & 0xffff) == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar2 = FUN_004183f7(param_1,0x4b);
      local_10 = CONCAT22(local_10._2_2_,(short)uVar2);
      if ((uVar2 & 0xffff) == 0x8000) {
        uVar3 = 5;
      }
      else {
        uVar2 = FUN_004183f7(param_1,0x26);
        if ((uVar2 & 0xffff) == 0x8000) {
          uVar3 = 5;
        }
        else if ((local_10 & 0xffff) == 0xffff) {
          uVar3 = 0;
        }
        else {
          FUN_00418cd0(local_1c,(byte)local_8,(byte)local_c);
          uVar5 = 0;
          if ((uVar2 & 0xffff) != 0) {
            FUN_0045503f(&DAT_004b4250,(byte)local_8,(byte)local_c);
            uVar5 = extraout_var;
          }
          uVar6 = FUN_0044fa7e(CONCAT22(uVar5,local_1c[0]));
          local_28 = (int)uVar6;
          local_24 = (int)((ulonglong)uVar6 >> 0x20);
          local_18 = local_28 + 0x18;
          local_14 = local_24 + 0x18;
          if (-1 < local_18) {
            iVar4 = FUN_00455e44(0x4b4250);
            if ((local_18 < iVar4) && (0x37 < local_14)) {
              iVar4 = FUN_00455e6b(0x4b4250);
              if (local_14 < iVar4 + 0x38) {
                if ((local_10 & 0xffff) == 0x6d) {
                  FUN_00421879(local_18,local_14);
                }
                else if ((local_10 & 0xffff) < 100) {
                  uVar3 = 0x44c00;
                  iVar4 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
                  FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,
                               CONCAT31((int3)((uint)extraout_EDX >> 8),(undefined1)local_10),iVar4,
                               uVar3);
                  bVar1 = FUN_004019a4(&DAT_004917b0,1,(int)&local_18);
                  if (bVar1 != 0) {
                    FUN_00401e5c(&DAT_004917b0,(void *)0x0);
                  }
                  FUN_004016ab(&DAT_004917b0);
                }
                else {
                  FUN_004217ff(&DAT_00497af8,
                               CONCAT31((int3)((uint)extraout_ECX >> 8),(undefined1)local_10));
                }
              }
            }
          }
          uVar3 = 1;
        }
      }
    }
  }
  return uVar3;
}

