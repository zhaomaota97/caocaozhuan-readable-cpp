/* Ghidra pseudocode, not original source. Address: 0044faf1 */

void __cdecl FUN_0044faf1(uint param_1,uint param_2,byte param_3,uint param_4)

{
  ushort uVar1;
  uint uVar2;
  undefined2 *puVar3;
  int iVar4;
  char local_28 [20];
  int local_14;
  undefined1 local_10;
  byte bStack_f;
  int local_c;
  undefined1 local_8;
  
  puVar3 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  local_10 = (undefined1)*puVar3;
  bStack_f = (byte)((ushort)*puVar3 >> 8);
  iVar4 = FUN_0047fc5a(local_28);
  local_8 = (undefined1)iVar4;
  if (param_2 != 0) {
    uVar1 = CONCAT11(bStack_f,local_10);
    local_c = FUN_00451a93(0x4b4250);
    local_c = (uVar1 & 0xff) * 0x30 - local_c;
    uVar2 = (uint)bStack_f;
    local_14 = FUN_00451aa4(0x4b4250);
    local_14 = uVar2 * 0x30 - local_14;
    FUN_0042f114(local_28,param_2);
    if ((((-1 < local_c) && (iVar4 = FUN_00455e44(0x4b4250), local_c < iVar4)) && (-1 < local_14))
       && (iVar4 = FUN_00455e6b(0x4b4250), local_14 < iVar4)) {
      local_14 = local_14 + 0x38;
      FUN_0040ed36(&DAT_00492f38,4);
      FUN_0040ec84(&DAT_00492f38,param_3);
      FUN_0040ecbc(&DAT_00492f38,0);
      FUN_0040ed0a(&DAT_00492f38,1);
      FUN_0040ecf4(&DAT_00492f38,param_4 & 0xff);
      MoveToXY(&DAT_00492f38,(int)(local_c + (local_c >> 0x1f & 7U)) >> 3,local_14);
      FUN_0041e5db();
      FUN_0040faa0();
      FUN_0041e5f6();
      FUN_0040ed0a(&DAT_00492f38,0);
    }
  }
  return;
}

