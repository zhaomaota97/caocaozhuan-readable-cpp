/* Ghidra pseudocode, not original source. Address: 00402a2e */

undefined4 __thiscall FUN_00402a2e(void *this,uint param_1)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  DWORD DVar4;
  undefined4 uVar5;
  byte bVar6;
  int iVar7;
  
  bVar6 = (byte)((ulonglong)(param_1 & 0xff) %
                (ulonglong)(longlong)(int)(uint)*(byte *)((int)this + 0x1c));
  FUN_0041921f((void *)((int)this + 8),(uint)bVar6 * 0x14 + 0x14,0);
  iVar2 = FUN_00419167((void *)((int)this + 8),(LPVOID)((int)this + 0x30),0x14);
  if (iVar2 == 0x14) {
    iVar2 = (uint)*(byte *)((int)this + 0x1c) * 0x14 + 0x14;
    if (*(int *)((int)this + 0xc) == 0) {
      if (*(int *)((int)this + 0x44) == 0) {
        iVar3 = FUN_004036c0((int)this);
        iVar3 = FUN_00402544(this,iVar3);
        *(int *)((int)this + 0x44) = iVar3;
      }
      iVar7 = 0;
      bVar1 = *(byte *)((int)this + 0x30);
      iVar3 = FUN_004036c0((int)this);
      FUN_0041921f((void *)((int)this + 8),iVar2 + (uint)bVar1 * iVar3,iVar7);
      DVar4 = FUN_004036c0((int)this);
      iVar3 = FUN_00419167((void *)((int)this + 8),*(LPVOID *)((int)this + 0x44),DVar4);
      iVar7 = FUN_004036c0((int)this);
      if (iVar3 != iVar7) {
        return 0;
      }
    }
    else {
      *(undefined4 *)((int)this + 0x44) =
           *(undefined4 *)(*(int *)((int)this + 0xc) + (uint)*(byte *)((int)this + 0x30) * 4);
    }
    bVar1 = *(byte *)((int)this + 0x1d);
    iVar3 = FUN_004036c0((int)this);
    iVar2 = iVar2 + (uint)bVar1 * iVar3;
    if (*(int *)((int)this + 0x34) != 0) {
      if (*(int *)((int)this + 0xc) == 0) {
        if (*(int *)((int)this + 0x48) == 0) {
          iVar3 = FUN_004036c0((int)this);
          iVar3 = FUN_00402544(this,iVar3);
          *(int *)((int)this + 0x48) = iVar3;
        }
        iVar7 = 0;
        bVar1 = *(byte *)((int)this + 0x32);
        iVar3 = FUN_004036c0((int)this);
        FUN_0041921f((void *)((int)this + 8),iVar2 + (uint)bVar1 * iVar3,iVar7);
        DVar4 = FUN_004036c0((int)this);
        iVar3 = FUN_00419167((void *)((int)this + 8),*(LPVOID *)((int)this + 0x48),DVar4);
        iVar7 = FUN_004036c0((int)this);
        if (iVar3 != iVar7) {
          return 0;
        }
      }
      else {
        *(undefined4 *)((int)this + 0x48) =
             *(undefined4 *)
              (*(int *)((int)this + 0xc) + 0xa0 + (uint)*(byte *)((int)this + 0x32) * 4);
      }
    }
    bVar1 = *(byte *)((int)this + 0x1e);
    iVar3 = FUN_004036c0((int)this);
    if (*(char *)((int)this + 0x31) != -1) {
      if (*(int *)((int)this + 0x4c) == 0) {
        iVar7 = FUN_00402544(this,0x300);
        *(int *)((int)this + 0x4c) = iVar7;
      }
      FUN_0041921f((void *)((int)this + 8),
                   iVar2 + (uint)bVar1 * iVar3 + (uint)*(byte *)((int)this + 0x31) * 0x300,0);
      iVar2 = FUN_00419167((void *)((int)this + 8),*(LPVOID *)((int)this + 0x4c),0x300);
      if (iVar2 != 0x300) {
        return 0;
      }
    }
    *(byte *)((int)this + 0x58) = bVar6;
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  return uVar5;
}

