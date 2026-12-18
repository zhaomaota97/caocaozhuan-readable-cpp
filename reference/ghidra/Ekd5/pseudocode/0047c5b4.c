/* Ghidra pseudocode, not original source. Address: 0047c5b4 */

undefined4 __thiscall FUN_0047c5b4(void *this,undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  while( true ) {
    iVar1 = FUN_0047c32a(this);
    if (iVar1 != 0) break;
    FUN_0047eac4();
  }
  FUN_0047c567(this,param_1);
  FUN_0047c593(this,param_2);
  FUN_0047c2aa(this,FUN_0047c647,1);
  FUN_0047c39a(this);
  return 1;
}

