/* Ghidra pseudocode, not original source. Address: 004684cc */

undefined4 __thiscall FUN_004684cc(void *this,byte *param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  void *this_00;
  undefined4 uVar4;
  byte *pbVar5;
  uint uVar6;
  ushort *puVar7;
  int iVar8;
  WPARAM local_54;
  ushort local_44 [32];
  
  if (*(int *)(param_1 + 4) != 0) {
    FUN_00465392();
    uVar2 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    FUN_0040e1d0(0x4b0770);
    uVar3 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    this_00 = (void *)FUN_00472f30(*(int *)((int)this + 0x50));
    uVar3 = FUN_004065f0(this_00,uVar3);
    if (((uVar3 & 0xff) != 0xff) && (bVar1 = FUN_0040d6e0(0x4b0770), 199 < bVar1)) {
      FUN_00463e67((int)this);
      iVar8 = 0;
      puVar7 = (ushort *)&DAT_0048e720;
      uVar2 = FUN_0040d28f(0x4b0770);
      uVar4 = FUN_0045f670((undefined4 *)(&DAT_004aeb68 + (uVar2 & 0xff) * 0x28));
      FUN_0046d9a4(*(HWND *)((int)this + 0xc),uVar4,puVar7,iVar8);
      FUN_00463e95(this);
      return 0;
    }
    iVar8 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    uVar4 = FUN_0045f710(&DAT_004a1140 + (uint)*param_1 * 0x19);
    wsprintfA((LPSTR)local_44,&DAT_00486d48,uVar4,iVar8);
    FUN_00463e67((int)this);
    iVar8 = 1;
    puVar7 = local_44;
    uVar3 = FUN_0040d28f(0x4b0770);
    uVar4 = FUN_0041a170((int)(&DAT_004aeb68 + (uVar3 & 0xff) * 0x28));
    uVar3 = FUN_0046d9a4(*(HWND *)((int)this + 0xc),uVar4,puVar7,iVar8);
    if (uVar3 != 0) {
      uVar3 = FUN_0040e1d0(0x4b0770);
      FUN_0040dc23(&DAT_004b0770,uVar2);
      uVar2 = FUN_0040e1d0(0x4b0770);
      SetDlgItemInt(*(HWND *)((int)this + 0xc),0x475,uVar2,0);
      for (local_54 = 0; iVar8 = FUN_0041c3c0((int)this), (int)local_54 < iVar8;
          local_54 = local_54 + 1) {
        pbVar5 = (byte *)FUN_00463f9c(this,local_54);
        uVar6 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*pbVar5 * 0x19));
        if ((uVar6 <= uVar3) &&
           (uVar6 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*pbVar5 * 0x19)), uVar2 < uVar6)) {
          SendMessageA(*(HWND *)((int)this + 0x10),0x1015,local_54,local_54);
        }
      }
      FUN_00464060(this,param_1);
      FUN_00463e95(this);
      return 1;
    }
    FUN_00463e95(this);
  }
  return 0;
}

