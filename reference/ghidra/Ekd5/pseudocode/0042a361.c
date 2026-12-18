/* Ghidra pseudocode, not original source. Address: 0042a361 */

uint __fastcall FUN_0042a361(ushort *param_1)

{
  bool bVar1;
  uint uVar2;
  ushort *puVar3;
  byte bVar4;
  ushort local_c [2];
  byte *local_8;
  
  if (param_1[1] < *param_1) {
    param_1[1] = param_1[1] + 1;
    puVar3 = param_1;
LAB_0042a4a9:
    uVar2 = (uint)puVar3 & 0xffff0000;
  }
  else {
    param_1[1] = 0;
    bVar1 = false;
    if (param_1[0x1e] == 0xffff) {
      uVar2 = 0xffff;
    }
    else {
      local_8 = (byte *)FUN_0047fa40(&DAT_004ae4c8,(uint)param_1[0x1f],0,4);
      while( true ) {
        uVar2 = FUN_00427f04(local_8,local_c);
        puVar3 = (ushort *)(uVar2 & 0xff);
        if (puVar3 == (ushort *)0xef) break;
        if (bVar1) goto LAB_0042a4a9;
        bVar4 = (byte)uVar2 & 0xf;
        bVar1 = true;
        if ((uVar2 & 0xf0) == 0) {
          FUN_0042a4f5(param_1,(ushort)bVar4);
        }
        else if (((byte)uVar2 & 0xf0) == 0x10) {
          param_1[0x17] = (ushort)bVar4;
        }
        local_8 = FUN_00427f2e(local_8);
        param_1[0x1f] = param_1[0x1f] + local_c[0];
      }
      uVar2 = 0xffff;
    }
  }
  return uVar2;
}

