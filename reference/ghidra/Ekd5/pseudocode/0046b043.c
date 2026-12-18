/* Ghidra pseudocode, not original source. Address: 0046b043 */

void __thiscall FUN_0046b043(void *this,byte *param_1)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  UINT uValue;
  undefined4 uVar6;
  ushort *puVar7;
  int iVar8;
  BOOL bSigned;
  ushort local_84 [64];
  
  uVar3 = FUN_0040c7a9(&DAT_004a1140 + (uint)*param_1 * 0x19,
                       CONCAT31((int3)((uint)this >> 8),param_1[2]));
  FUN_0040e1d0(0x4b0770);
  uVar4 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
  if ((uVar4 & 0xff) == 2) {
    uVar4 = uVar3;
    uVar5 = FUN_0045f710(&DAT_004a1140 + (uint)*param_1 * 0x19);
    wsprintfA((LPSTR)local_84,&DAT_00486df8,uVar5,uVar4);
  }
  else {
    uVar4 = uVar3;
    uVar5 = FUN_0045f710(&DAT_004a1140 + (uint)*param_1 * 0x19);
    wsprintfA((LPSTR)local_84,&DAT_00486dd8,(uint)param_1[2],uVar5,uVar4);
  }
  FUN_00463e67((int)this);
  iVar8 = 2;
  puVar7 = local_84;
  uVar4 = FUN_0040d28f(0x4b0770);
  uVar5 = FUN_0041a170((int)(&DAT_004aeb68 + (uVar4 & 0xff) * 0x28));
  uVar4 = FUN_0046d9a4(*(HWND *)((int)this + 0xc),uVar5,puVar7,iVar8);
  if (uVar4 != 0) {
    FUN_00463f36((int)this);
    FUN_00463dfa(this,param_1);
    FUN_004640cd(this);
    FUN_00463f67((int)this);
    FUN_0040dbed(&DAT_004b0770,uVar3);
    bSigned = 0;
    uValue = FUN_0040e1d0(0x4b0770);
    SetDlgItemInt(*(HWND *)((int)this + 0xc),0x475,uValue,bSigned);
    if (param_1[1] < 200) {
      bVar1 = FUN_0040d51b(&DAT_004b0770,param_1[1]);
      if (bVar1 != 0xff) {
        uVar5 = FUN_0045f710(&DAT_004a1140 + (uint)bVar1 * 0x19);
        uVar6 = FUN_0045f710(&DAT_004a1140 + (uint)*param_1 * 0x19);
        wsprintfA((LPSTR)local_84,&DAT_00486e40,(uint)param_1[2],uVar6,uVar5);
        iVar8 = 0;
        puVar7 = local_84;
        uVar3 = FUN_0040d28f(0x4b0770);
        uVar5 = FUN_0041a170((int)(&DAT_004aeb68 + (uVar3 & 0xff) * 0x28));
        FUN_0046d9a4(*(HWND *)((int)this + 0xc),uVar5,puVar7,iVar8);
        cVar2 = FUN_0040da45(&DAT_004b0770,bVar1);
        if (cVar2 == '\x01') {
          FUN_0046b6b6(*(void **)((int)this + 0x50),bVar1);
        }
      }
      *(undefined1 *)((int)this + (uint)param_1[1] * 8 + 0x54) = 0xff;
      *(undefined1 *)((int)this + (uint)param_1[1] * 8 + 0x56) = 0;
      *(undefined1 *)((int)this + (uint)param_1[1] * 8 + 0x57) = 0;
    }
    PostMessageA(*(HWND *)((int)this + 0xc),0x405,0,(uint)param_1[1]);
  }
  FUN_00463e95(this);
  return;
}

