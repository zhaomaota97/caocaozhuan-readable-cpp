/* Ghidra pseudocode, not original source. Address: 00443773 */

void __thiscall FUN_00443773(void *this,int param_1,int param_2)

{
  int *piVar1;
  char *pcVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  size_t sVar6;
  int local_28;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  piVar1 = (int *)((int)this + (uint)(param_1 != 0) * 0x2c + 4);
  if (param_2 == 0) {
    if (param_1 == 0) {
      local_14 = piVar1[6];
    }
    else {
      pcVar2 = (char *)FUN_00407757(*piVar1);
      iVar4 = FUN_0047fc5a(pcVar2);
      local_14 = piVar1[4] + iVar4 * -0x20 + -0x20;
    }
    pcVar2 = (char *)FUN_00407757(*piVar1);
    iVar4 = FUN_0047fc5a(pcVar2);
    local_c = local_14 + iVar4 * 0x20;
    local_10 = piVar1[7];
    local_8 = local_10 + 0x40;
    FUN_0041e5db();
    iVar4 = 0;
    pcVar2 = (char *)FUN_00407757(*piVar1);
    FUN_0041ecf8(local_14,local_10,local_c,local_8,0x40,7,0x18,pcVar2,iVar4);
    iVar4 = 0;
    pcVar2 = (char *)FUN_00407757(*piVar1);
    FUN_0041ecf8(local_14,local_10,local_c,local_8,0x40,6,0x18,pcVar2,iVar4);
    iVar4 = 0;
    pcVar2 = (char *)FUN_00407757(*piVar1);
    FUN_0041ecf8(local_14,local_10,local_c,local_8,0x40,2,
                 (-(uint)(param_1 != 0) & 0xffffff7e) + 0xac,pcVar2,iVar4);
    iVar4 = 0;
    pcVar2 = (char *)FUN_00407757(*piVar1);
    FUN_0041ecf8(local_14,local_10,local_c,local_8,0x40,1,
                 (-(uint)(param_1 != 0) & 0xffffffee) + 0x3c,pcVar2,iVar4);
    FUN_0047d239(4,(-(uint)(param_1 != 0) & 0xffffffee) + 0x3a,0);
    sVar6 = 0;
    iVar5 = 1;
    iVar4 = 0;
    pcVar2 = (char *)FUN_00407757(*piVar1);
    FUN_0041e9b4(&local_14,0x20,0x40,pcVar2,iVar4,iVar5,sVar6);
    FUN_0041e5f6();
  }
  else {
    iVar4 = piVar1[4];
    pcVar2 = (char *)FUN_00407757(*piVar1);
    uVar3 = FUN_0047fc5a(pcVar2);
    if (param_1 == 0) {
      local_28 = piVar1[5] + 0x58;
    }
    else {
      local_28 = piVar1[5] + -0x18;
    }
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ed0a(&DAT_00492f38,1);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040ecbc(&DAT_00492f38,0);
    MoveToXY(&DAT_00492f38,(iVar4 + 0x20U >> 3) - (uVar3 >> 1),local_28);
    FUN_004403aa((void *)piVar1[1],0);
    FUN_0040ed0a(&DAT_00492f38,0);
  }
  return;
}

