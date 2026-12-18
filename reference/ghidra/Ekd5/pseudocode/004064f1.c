/* Ghidra pseudocode, not original source. Address: 004064f1 */

void __thiscall FUN_004064f1(void *this,byte param_1,byte param_2)

{
  int iVar1;
  
  FUN_004061fc(this,param_1,param_2);
  *(undefined1 *)((int)this + 0x608) = 0;
  while (*(byte *)((int)this + 0x608) < 2) {
    FUN_00405e03(this);
    FUN_00405744(this);
    FUN_00405889(this);
    iVar1 = FUN_00406181((int)this);
    if (iVar1 == 0) break;
    *(char *)((int)this + 0x608) = *(char *)((int)this + 0x608) + '\x01';
  }
  FUN_00405c6c(this);
  FUN_0040639a(this);
  return;
}

