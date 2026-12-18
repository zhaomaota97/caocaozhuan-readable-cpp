/* Ghidra pseudocode, not original source. Address: 004118d4 */

char __cdecl FUN_004118d4(void *param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  char cVar5;
  undefined4 local_14;
  
  uVar2 = FUN_004183f7(param_1,0x28);
  if ((uVar2 & 0xffff) == 0x8000) {
    cVar5 = '\x05';
  }
  else {
    uVar3 = FUN_004183f7(param_1,4);
    if (uVar3 == 0x80000000) {
      cVar5 = '\x05';
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x24);
      if ((uVar4 & 0xffff) == 0x8000) {
        cVar5 = '\x05';
      }
      else {
        local_14 = 0;
        uVar2 = uVar2 & 0xffff;
        if (uVar2 == 0) {
          local_14 = FUN_0040e1d0(0x4b0770);
        }
        else if (uVar2 == 1) {
          local_14 = FUN_0040d28f(0x4b0770);
          local_14 = local_14 & 0xff;
        }
        else if (uVar2 == 2) {
          bVar1 = FUN_00418c30(0x4b0770);
          local_14 = (uint)bVar1;
        }
        if ((uVar4 & 0xffff) == 0) {
          cVar5 = '\x01' - (local_14 < uVar3);
        }
        else if ((uVar4 & 0xffff) == 1) {
          cVar5 = local_14 < uVar3;
        }
        else {
          cVar5 = local_14 == uVar3;
        }
      }
    }
  }
  return cVar5;
}

