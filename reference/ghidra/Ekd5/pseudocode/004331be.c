/* Ghidra pseudocode, not original source. Address: 004331be */

void __thiscall FUN_004331be(void *this,undefined4 param_1,undefined4 param_2,int param_3)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 extraout_EDX;
  undefined4 uVar3;
  byte local_c;
  char cStack_b;
  ushort uStack_a;
  undefined1 local_8;
  undefined1 uStack_7;
  undefined2 uStack_6;
  
  bVar1 = FUN_00432aa1(this,0xffff);
  if (bVar1 != 0xff) {
    puVar2 = (undefined4 *)((int)this + (uint)bVar1 * 0xc);
    local_8 = SUB41(puVar2,0);
    uStack_7 = (undefined1)((uint)puVar2 >> 8);
    uStack_6 = (undefined2)((uint)puVar2 >> 0x10);
    *puVar2 = param_1;
    puVar2[1] = param_2;
    puVar2[2] = param_3 + 0x28;
    FUN_0047e9f1(0x3a,1,&local_c);
    uVar3 = extraout_EDX;
    if (((local_c == 0) && (uVar3 = 0, cStack_b == '\0')) && ((uStack_a & 0xff) == 0)) {
      FUN_00432ed9(this,0,bVar1,1,0);
    }
    else {
      FUN_00432ed9(this,CONCAT31((int3)((uint)uVar3 >> 8),bVar1),bVar1,1,1);
    }
  }
  return;
}

