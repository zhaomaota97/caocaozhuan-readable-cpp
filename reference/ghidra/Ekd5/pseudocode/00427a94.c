/* Ghidra pseudocode, not original source. Address: 00427a94 */

void FUN_00427a94(void)

{
  void *this;
  ushort uVar1;
  short sVar2;
  short local_c [2];
  ushort local_8 [2];
  
  FUN_0047cae3(0);
  FUN_0047d1f1(4,0,0);
  for (uVar1 = 0; uVar1 < DAT_00498074; uVar1 = uVar1 + 1) {
    this = (void *)(&DAT_0049efc0)[uVar1];
    local_8[0] = FUN_0042aa20((int)this);
    local_c[0] = FUN_0042add0((int)this);
    sVar2 = FUN_0042adf0((int)this);
    FUN_004272c5((short *)local_8,local_c,sVar2);
    local_c[0] = local_c[0] + 0x28;
    FUN_0042a2c4(this,local_8[0],local_c[0]);
  }
  FUN_0047d1f1(0,0,0);
  return;
}

