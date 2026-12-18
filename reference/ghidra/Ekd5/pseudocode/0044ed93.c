/* Ghidra pseudocode, not original source. Address: 0044ed93 */

void __thiscall FUN_0044ed93(void *this,int param_1)

{
  byte bVar1;
  
  FUN_00449eca((int)this);
  FUN_0044ac28(this,*(char *)((int)this + 2) + 1,0,param_1);
  if (param_1 == 0) {
    *(undefined1 *)((int)this + 0x10) = 0;
    FUN_0044c601();
    if (*(char *)((int)this + 1) != '\0') {
      return;
    }
    for (bVar1 = 0; bVar1 < 0x23; bVar1 = bVar1 + 1) {
      FUN_0043c7d6((uint *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      FUN_0043c975((uint *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    }
    FUN_0044df61(0);
    for (bVar1 = 0; bVar1 < 0x23; bVar1 = bVar1 + 1) {
      FUN_0043cddd((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    }
  }
  *(undefined4 *)((int)this + 0x520) = 1;
  FUN_00449de6(1);
  FUN_0044e0d9((int)this);
  *(undefined4 *)((int)this + 0x520) = 0;
  FUN_00449de6(0);
  if (*(char *)((int)this + 1) == '\0') {
    FUN_0044e851(this);
  }
  return;
}

